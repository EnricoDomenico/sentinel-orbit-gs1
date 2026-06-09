# 🛰️ SENTINEL·ORBIT — Detecção Orbital de Incêndios com Fusão de Dados e IA

**Global Solution 2026.1 — Tecnologia Espacial Aplicada a Desafios Reais**
FIAP · Graduação ON em Inteligência Artificial · 2º Ano · Fase 3

---

## 👨‍💻 Integrantes

| Nome completo | RM |
|---------------|----|
| [NOME COMPLETO 1] | [RM1] |
| [NOME COMPLETO 2] | [RM2] |
| [NOME COMPLETO 3] | [RM3] |
| [NOME COMPLETO 4] | [RM4] |
| [NOME COMPLETO 5] | [RM5] |

---

## 🎯 A Proposta

Incêndios florestais são detectados por satélites (NASA FIRMS, INPE), mas a
detecção orbital sozinha gera **falsos positivos** (reflexão solar, atividade
industrial, nuvens quentes) e não confirma o que acontece no solo. Sensores de
solo, por outro lado, têm alcance limitado.

O **SENTINEL·ORBIT** resolve isso fundindo as duas camadas:

> **O satélite vê do espaço, o sensor confirma no solo, e a IA decide e explica.**

Quando ambas as camadas concordam na mesma região, a confiança dispara e o
sistema prioriza a resposta. Quando só uma detecta, o evento é tratado como
suspeita — reduzindo alarmes falsos.

Conecta-se diretamente à economia espacial (dados orbitais aplicados a desafios
reais da Terra) e aos ODS 13 (ação climática), 15 (vida terrestre), 9 (inovação)
e 11 (comunidades sustentáveis).

---

## 🧩 Arquitetura e Integração de Disciplinas

```
   CAMADA ORBITAL                      CAMADA DE SOLO (Edge)
   ┌────────────────┐                  ┌────────────────────┐
   │ Imagem satélite│                  │ ESP32 + DHT22 + MQ-2│
   │ Visão Comp.    │                  │ Edge Computing      │
   │ (OpenCV)       │                  │ + MQTT (nuvem)      │
   └───────┬────────┘                  └─────────┬──────────┘
           │ focos (x,y,área,intensidade)        │ temp, fumaça, nível
           └──────────────────┬──────────────────┘
                              ▼
                  ┌───────────────────────┐
                  │  AGENTE DE FUSÃO       │
                  │  IA Generativa + RAG   │
                  │  (protocolos INPE/DC)  │
                  └───────────┬───────────┘
                              ▼
                  ┌───────────────────────┐
                  │  INTERFACE 3D (HUD)    │
                  │  globo + laudo + news  │
                  └───────────────────────┘
```

| Disciplina (Fases 2-3) | Onde aparece |
|------------------------|--------------|
| Visão Computacional | `src/vision` — detecção de focos de calor em imagem de satélite (OpenCV) |
| IoT + Edge/Fog Computing | `src/esp32` — nó ESP32 com decisão na borda e publicação MQTT |
| IA Generativa | `src/agent` — geração de laudo operacional em linguagem natural |
| NLP / RAG | `src/agent` — recuperação de protocolos INPE/Defesa Civil |
| Front-end / Dashboards | `src/web` — interface 3D interativa estilo HUD |
| Governança em IA | tratamento de falsos positivos, confiança, transmissão mínima |

---

## 📁 Estrutura

```
SENTINEL-ORBIT/
├── data/                       bases de conhecimento e dados de exemplo
│   └── base_conhecimento.json  protocolos INPE/Defesa Civil (RAG)
├── docs/                       diagramas, imagens e PDF de entrega
├── src/
│   ├── web/index.html          interface 3D (globo HUD)
│   ├── esp32/                  firmware + diagrama Wokwi
│   ├── vision/detector_focos.py
│   └── agent/fusao_agente.py
└── README.md
```

---

## ▶️ Como Executar

### 1. Interface 3D (globo)
Requer um servidor local (usa Three.js via CDN / ES modules):
```bash
cd src/web
python -m http.server 8000     # Windows: py -m http.server 8000
```
Abra http://localhost:8000

Para o laudo gerado por IA: obtenha uma chave grátis em
https://aistudio.google.com e cole na barra "GEMINI KEY" no topo (fica salva
apenas no seu navegador).

### 2. Nó de solo (ESP32) — simulação
1. Acesse https://wokwi.com → New Project → ESP32
2. Cole `src/esp32/sentinel_edge.ino` no editor
3. Cole `src/esp32/diagram.json` na aba diagram
4. Crie `libraries.txt` com o conteúdo do arquivo correspondente
5. Inicie a simulação e gire o potenciômetro (MQ-2) para simular fumaça

### 3. Visão computacional
```bash
cd src/vision
pip install opencv-python numpy
python detector_focos.py --demo
```

### 4. Agente de fusão + RAG
```bash
cd src/agent
pip install anthropic        # opcional; sem chave roda em modo offline
python fusao_agente.py
```

---

## 🛠️ Tecnologias

Three.js · OpenCV · Python · ESP32 (Arduino/C++) · MQTT · IA Generativa
(Gemini / Claude) · RAG · Edge Computing · NASA FIRMS API

---

## 🎥 Demonstração

Vídeo (YouTube, não listado): **[INSERIR LINK]**

---

## 📄 Documentação completa

PDF de entrega em `docs/`.
