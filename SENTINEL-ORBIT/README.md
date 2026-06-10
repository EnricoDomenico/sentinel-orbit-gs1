<div align="center">

<img src="../assets/logo-fiap.png" alt="FIAP" width="160"/>

# 🛰️ SENTINEL·ORBIT

### Detecção Orbital de Incêndios com Fusão de Dados e IA

**Global Solution 2026.1 — FIAP · Graduação em Inteligência Artificial · 2º Ano · Fase 3**

---

![Python](https://img.shields.io/badge/Python-3.x-blue?style=flat-square&logo=python)
![Three.js](https://img.shields.io/badge/Three.js-WebGL-black?style=flat-square&logo=threedotjs)
![ESP32](https://img.shields.io/badge/ESP32-IoT-red?style=flat-square&logo=espressif)
![IA](https://img.shields.io/badge/IA-Generativa%20%2B%20RAG-green?style=flat-square)
![FIAP](https://img.shields.io/badge/FIAP-Global%20Solution-ED145B?style=flat-square)

</div>

---

## 📋 Sumário

- [👨‍💻 Integrantes](#-integrantes)
- [🎯 Sobre o Projeto](#-sobre-o-projeto)
- [🧩 Arquitetura e Integração de Disciplinas](#-arquitetura-e-integração-de-disciplinas)
- [📁 Estrutura de Pastas](#-estrutura-de-pastas)
- [▶️ Como Executar](#️-como-executar)
- [🛠️ Tecnologias Utilizadas](#️-tecnologias-utilizadas)
- [🎥 Demonstração](#-demonstração)

---

## 👨‍💻 Integrantes

| Nome | RM |
|------|----|
| Enrico | RM561352 |
| Daniel | RM566069 |
| Davi | RM566336 |

---

## 🎯 Sobre o Projeto

Incêndios florestais são detectados por satélites (NASA FIRMS, INPE), mas a detecção orbital sozinha gera **falsos positivos** — reflexo solar, atividade industrial, nuvens quentes. Sensores de solo confirmam o que acontece no terreno, mas têm alcance limitado.

O **SENTINEL·ORBIT** resolve isso fundindo as duas camadas:

> **O satélite vê do espaço, o sensor confirma no solo, e a IA decide e explica.**

Quando ambas as camadas concordam na mesma região, a confiança sobe e o sistema prioriza a resposta. Quando só uma detecta, o evento é tratado como suspeita — reduzindo alarmes falsos e priorizando recursos da Defesa Civil.

Conecta-se diretamente à economia espacial e aos **ODS 13** (ação climática), **ODS 15** (vida terrestre), **ODS 9** (inovação) e **ODS 11** (comunidades sustentáveis).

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
| **Visão Computacional** | `src/vision` — detecção de focos de calor em imagem de satélite (OpenCV) |
| **IoT + Edge/Fog Computing** | `src/esp32` — nó ESP32 com decisão na borda e publicação MQTT |
| **IA Generativa** | `src/agent` — geração de laudo operacional em linguagem natural |
| **NLP / RAG** | `src/agent` — recuperação de protocolos INPE/Defesa Civil |
| **Front-end / Dashboards** | `src/web` — interface 3D interativa estilo HUD |
| **Governança em IA** | tratamento de falsos positivos, confiança, transmissão mínima |

---

## 📁 Estrutura de Pastas

```
SENTINEL-ORBIT/
├── data/
│   ├── base_conhecimento.json
│   ├── entrada_orbital.json
│   └── saida_laudo.json
├── docs/
│   ├── satelite_demo.png
│   └── satelite_detectado.png
├── src/
│   ├── web/index.html
│   ├── esp32/sentinel_edge.ino
│   ├── vision/detector_focos.py
│   └── agent/fusao_agente.py
└── README.md
```

---

## ▶️ Como Executar

### 1. Interface 3D (globo HUD)

```bash
cd src/web
py -m http.server 8000
# Abrir: http://localhost:8000
```

Para laudo por IA: obtenha chave gratuita em [aistudio.google.com](https://aistudio.google.com), cole na barra **GEMINI KEY** e clique **OK**.

### 2. ESP32 — Simulação Wokwi

Acesse [wokwi.com](https://wokwi.com), crie projeto ESP32, cole `sentinel_edge.ino` e `diagram.json`.

### 3. Visão Computacional

```bash
cd src/vision
pip install opencv-python numpy
python detector_focos.py --demo
```

### 4. Agente de Fusão + RAG

```bash
cd src/agent
pip install anthropic
python fusao_agente.py
```

---

## 🛠️ Tecnologias Utilizadas

| Camada | Tecnologias |
|--------|-------------|
| **Interface 3D** | Three.js r160, OrbitControls, GLSL shaders, HTML/CSS/JS |
| **IA Generativa** | Gemini 2.5 Flash, Google Search grounding |
| **Visão Computacional** | Python 3, OpenCV, NumPy |
| **IoT / Edge** | ESP32, DHT22, MQ-2, C++ Arduino, MQTT, Wokwi |
| **Dados Orbitais** | NASA FIRMS API (VIIRS SNPP NRT) |
| **RAG** | LangChain, base de conhecimento JSON |
| **Mapas** | Carto Dark Tiles (sem API key) |

---

## 🎥 Demonstração

🎬 Video: **[INSERIR LINK]**

🔗 Repositorio: [github.com/EnricoDomenico/sentinel-orbit-gs1](https://github.com/EnricoDomenico/sentinel-orbit-gs1)

---

<div align="center">
<sub>Desenvolvido para a Global Solution 2026.1 — FIAP · Graduacao em IA</sub>
</div>