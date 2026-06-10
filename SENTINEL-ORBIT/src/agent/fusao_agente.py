"""
SENTINEL-ORBIT — Camada de Fusão Inteligente (Agente + RAG)
Disciplinas: IA Generativa (Cap 6) + NLP/RAG (Cap 10/11) + Governança (Cap 7).

O agente recebe:
  1. Saída da camada espacial (visão computacional / focos de satélite)
  2. Saída da camada de solo (ESP32 / sensores)
Recupera (RAG) os protocolos relevantes do INPE/Defesa Civil e usa o
Claude para CLASSIFICAR a gravidade e GERAR um laudo operacional acionável.

RAG aqui é uma recuperação por similaridade léxica simples (TF/keyword) —
suficiente para POC e 100% offline-friendly. Em produção trocaríamos por
embeddings + vetor store (documentado na seção de evolução do PDF).

Requer: ANTHROPIC_API_KEY no ambiente.
    pip install anthropic
    python fusao_agente.py
"""

import json
import os
import re
from pathlib import Path

try:
    from anthropic import Anthropic
except ImportError:
    Anthropic = None

BASE_DIR = Path(__file__).parent
MODELO = "claude-opus-4-20250514"  # ajuste conforme seu acesso


# ---------------- RAG: recuperação ----------------
def carregar_base():
    with open(BASE_DIR / "base_conhecimento.json", encoding="utf-8") as f:
        return json.load(f)


def tokenizar(texto):
    return set(re.findall(r"[a-zà-ú0-9]+", texto.lower()))


def recuperar_protocolos(consulta, base, k=3):
    """Recuperação léxica: ranqueia documentos por sobreposição de tokens."""
    q = tokenizar(consulta)
    ranking = []
    for doc in base:
        d = tokenizar(doc["titulo"] + " " + doc["texto"])
        score = len(q & d) / (len(q) + 1)
        ranking.append((score, doc))
    ranking.sort(key=lambda x: x[0], reverse=True)
    return [doc for _, doc in ranking[:k]]


# ---------------- Fusão dos sensores ----------------
def montar_consulta(orbital, solo):
    partes = []
    if orbital:
        partes.append(f"{orbital.get('n_focos', 0)} focos de calor detectados por satélite, "
                      f"confiança orbital {orbital.get('confianca_orbital', 0)}.")
    if solo:
        partes.append(f"Sensor de solo: temperatura {solo.get('temp')}°C, "
                      f"fumaça {solo.get('fumaca_adc')}, "
                      f"confiança local {solo.get('confianca_local', 0)}.")
    partes.append("classificação risco fogo nível resposta defesa civil validação cruzada")
    return " ".join(partes)


PROMPT_SISTEMA = """Você é o agente de decisão do SENTINEL-ORBIT, um sistema de \
detecção precoce de incêndios florestais que funde dados de satélite (camada \
orbital) com sensores de solo (camada edge/IoT).

Sua função: cruzar as duas camadas de dados com os protocolos oficiais \
recuperados (RAG) e produzir um laudo operacional.

Regras de governança (Cap 7 - IA Responsável):
- Nunca afirme certeza absoluta; trabalhe com níveis de confiança.
- Se apenas UMA camada detectou anomalia, sinalize como suspeita (risco de \
falso positivo) e NÃO recomende evacuação.
- Cite o protocolo que embasou cada decisão.
- Seja conciso e acionável.

Responda SOMENTE com JSON válido, sem markdown, neste formato:
{
  "nivel_gravidade": "<Observação|Atenção|Alerta|Emergência>",
  "confianca_combinada": <0-100>,
  "fusao": "<1 frase explicando como as duas camadas se combinaram>",
  "protocolos_aplicados": ["<id>", ...],
  "acao_recomendada": "<ação operacional concreta>",
  "laudo": "<2-3 frases em linguagem natural para a Defesa Civil>"
}"""


def classificar(orbital, solo, base):
    consulta = montar_consulta(orbital, solo)
    protocolos = recuperar_protocolos(consulta, base, k=3)

    contexto_rag = "\n".join(
        f"[{p['id']}] {p['fonte']} — {p['titulo']}: {p['texto']}"
        for p in protocolos
    )

    user_msg = f"""DADOS RECEBIDOS:

== Camada Orbital (Visão Computacional) ==
{json.dumps(orbital, ensure_ascii=False, indent=2)}

== Camada de Solo (ESP32/Edge) ==
{json.dumps(solo, ensure_ascii=False, indent=2)}

== Protocolos recuperados (RAG) ==
{contexto_rag}

Classifique a gravidade e gere o laudo."""

    if Anthropic is None or not os.getenv("ANTHROPIC_API_KEY"):
        # Fallback offline determinístico — permite demonstrar sem API/chave
        return fallback_offline(orbital, solo, protocolos)

    client = Anthropic()
    resp = client.messages.create(
        model=MODELO,
        max_tokens=700,
        system=PROMPT_SISTEMA,
        messages=[{"role": "user", "content": user_msg}],
    )
    texto = "".join(b.text for b in resp.content if b.type == "text")
    texto = texto.replace("```json", "").replace("```", "").strip()
    return json.loads(texto)


def fallback_offline(orbital, solo, protocolos):
    """Lógica de regras p/ rodar sem chave (backup na apresentação)."""
    conf_orb = orbital.get("confianca_orbital", 0) if orbital else 0
    conf_solo = solo.get("confianca_local", 0) if solo else 0
    duas_camadas = conf_orb > 0 and conf_solo > 0
    combinada = int(0.5 * conf_orb + 0.5 * conf_solo)
    if duas_camadas:
        combinada = min(100, combinada + 20)  # bônus de validação cruzada

    if combinada >= 80 and duas_camadas:
        nivel, acao = "Emergência", "Acionamento integrado + evacuação preventiva no raio de risco."
    elif combinada >= 60:
        nivel, acao = "Alerta", "Acionar Corpo de Bombeiros e brigadas; isolar a área."
    elif combinada >= 35:
        nivel, acao = "Atenção", "Notificar brigada local e reforçar monitoramento."
    else:
        nivel, acao = "Observação", "Manter monitoramento, sem acionamento."

    if not duas_camadas and nivel in ("Alerta", "Emergência"):
        nivel = "Atenção"
        acao = "Detecção por camada única — tratar como suspeita até confirmação cruzada."

    return {
        "nivel_gravidade": nivel,
        "confianca_combinada": combinada,
        "fusao": ("Ambas as camadas detectaram anomalia na mesma região (validação cruzada)."
                  if duas_camadas else "Detecção isolada por uma única camada."),
        "protocolos_aplicados": [p["id"] for p in protocolos],
        "acao_recomendada": acao,
        "laudo": (f"Evento classificado como {nivel} com {combinada}% de confiança combinada. "
                  f"{'Confirmação cruzada satélite+solo.' if duas_camadas else 'Aguardando confirmação.'} "
                  f"{acao}"),
        "_modo": "fallback_offline",
    }


if __name__ == "__main__":
    base = carregar_base()

    # Entrada da visão computacional (gerada por detector_focos.py)
    orb_path = BASE_DIR / "entrada_orbital.json"
    orbital = json.loads(orb_path.read_text(encoding="utf-8")) if orb_path.exists() else {
        "n_focos": 2, "confianca_orbital": 95
    }

    # Entrada simulada do ESP32 (cole o JSON do Serial Monitor do Wokwi)
    solo = {"evento": "ANOMALIA_SOLO", "temp": 52.3, "umidade": 22.0,
            "fumaca_adc": 2100, "confianca_local": 100, "lat": -22.34, "lon": -47.38}

    resultado = classificar(orbital, solo, base)
    print(json.dumps(resultado, ensure_ascii=False, indent=2))
    (BASE_DIR / "saida_laudo.json").write_text(
        json.dumps(resultado, ensure_ascii=False, indent=2), encoding="utf-8")
