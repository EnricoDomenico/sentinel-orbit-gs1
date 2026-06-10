<div align="center">

<img src="../assets/logo-fiap.png" alt="FIAP" width="160"/>

# ðŸ›°ï¸ SENTINELÂ·ORBIT

### DetecÃ§Ã£o Orbital de IncÃªndios com FusÃ£o de Dados e IA

**Global Solution 2026.1 â€” FIAP Â· GraduaÃ§Ã£o em InteligÃªncia Artificial Â· 2Âº Ano Â· Fase 3**

---

![Python](https://img.shields.io/badge/Python-3.x-blue?style=flat-square&logo=python)
![Three.js](https://img.shields.io/badge/Three.js-WebGL-black?style=flat-square&logo=threedotjs)
![ESP32](https://img.shields.io/badge/ESP32-IoT-red?style=flat-square&logo=espressif)
![IA](https://img.shields.io/badge/IA-Generativa%20%2B%20RAG-green?style=flat-square)
![FIAP](https://img.shields.io/badge/FIAP-Global%20Solution-ED145B?style=flat-square)

</div>

---

## ðŸ“‹ SumÃ¡rio

- [ðŸ‘¨â€ðŸ’» Integrantes](#-integrantes)
- [ðŸŽ¯ Sobre o Projeto](#-sobre-o-projeto)
- [ðŸ§© Arquitetura e IntegraÃ§Ã£o de Disciplinas](#-arquitetura-e-integraÃ§Ã£o-de-disciplinas)
- [ðŸ“ Estrutura de Pastas](#-estrutura-de-pastas)
- [â–¶ï¸ Como Executar](#ï¸-como-executar)
- [ðŸ› ï¸ Tecnologias Utilizadas](#ï¸-tecnologias-utilizadas)
- [ðŸŽ¥ DemonstraÃ§Ã£o](#-demonstraÃ§Ã£o)

---

## ðŸ‘¨â€ðŸ’» Integrantes

| Nome | RM |
|------|----|
| Enrico | RM561352 |
| Daniel | RM566069 |
| Davi | RM566336 |

---

## ðŸŽ¯ Sobre o Projeto

IncÃªndios florestais sÃ£o detectados por satÃ©lites (NASA FIRMS, INPE), mas a detecÃ§Ã£o orbital sozinha gera **falsos positivos** â€” reflexo solar, atividade industrial, nuvens quentes. Sensores de solo confirmam o que acontece no terreno, mas tÃªm alcance limitado.

O **SENTINELÂ·ORBIT** resolve isso fundindo as duas camadas:

> **O satÃ©lite vÃª do espaÃ§o, o sensor confirma no solo, e a IA decide e explica.**

Quando ambas as camadas concordam na mesma regiÃ£o, a confianÃ§a sobe e o sistema prioriza a resposta. Quando sÃ³ uma detecta, o evento Ã© tratado como suspeita â€” reduzindo alarmes falsos e priorizando recursos da Defesa Civil.

Conecta-se diretamente Ã  economia espacial (dados orbitais aplicados a desafios reais da Terra) e aos **ODS 13** (aÃ§Ã£o climÃ¡tica), **ODS 15** (vida terrestre), **ODS 9** (inovaÃ§Ã£o) e **ODS 11** (comunidades sustentÃ¡veis).

---

## ðŸ§© Arquitetura e IntegraÃ§Ã£o de Disciplinas

```
   CAMADA ORBITAL                      CAMADA DE SOLO (Edge)
   â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”                  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
   â”‚ Imagem satÃ©liteâ”‚                  â”‚ ESP32 + DHT22 + MQ-2â”‚
   â”‚ VisÃ£o Comp.    â”‚                  â”‚ Edge Computing      â”‚
   â”‚ (OpenCV)       â”‚                  â”‚ + MQTT (nuvem)      â”‚
   â””â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”˜                  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
           â”‚ focos (x,y,Ã¡rea,intensidade)        â”‚ temp, fumaÃ§a, nÃ­vel
           â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                              â–¼
                  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
                  â”‚  AGENTE DE FUSÃƒO       â”‚
                  â”‚  IA Generativa + RAG   â”‚
                  â”‚  (protocolos INPE/DC)  â”‚
                  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                              â–¼
                  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
                  â”‚  INTERFACE 3D (HUD)    â”‚
                  â”‚  globo + laudo + news  â”‚
                  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

| Disciplina (Fases 2â€“3) | Onde aparece |
|------------------------|--------------|
| **VisÃ£o Computacional** | `src/vision` â€” detecÃ§Ã£o de focos de calor em imagem de satÃ©lite (OpenCV) |
| **IoT + Edge/Fog Computing** | `src/esp32` â€” nÃ³ ESP32 com decisÃ£o na borda e publicaÃ§Ã£o MQTT |
| **IA Generativa** | `src/agent` â€” geraÃ§Ã£o de laudo operacional em linguagem natural |
| **NLP / RAG** | `src/agent` â€” recuperaÃ§Ã£o de protocolos INPE/Defesa Civil |
| **Front-end / Dashboards** | `src/web` â€” interface 3D interativa estilo HUD |
| **GovernanÃ§a em IA** | tratamento de falsos positivos, confianÃ§a, transmissÃ£o mÃ­nima |

---

## ðŸ“ Estrutura de Pastas

```
SENTINEL-ORBIT/
â”œâ”€â”€ data/
â”‚   â”œâ”€â”€ base_conhecimento.json   protocolos INPE/Defesa Civil (RAG)
â”‚   â”œâ”€â”€ entrada_orbital.json     exemplo de entrada do satÃ©lite
â”‚   â””â”€â”€ saida_laudo.json         exemplo de saÃ­da do agente
â”œâ”€â”€ docs/
â”‚   â”œâ”€â”€ satelite_demo.png        print da interface em funcionamento
â”‚   â””â”€â”€ satelite_detectado.png   exemplo de detecÃ§Ã£o orbital
â”œâ”€â”€ src/
â”‚   â”œâ”€â”€ web/
â”‚   â”‚   â””â”€â”€ index.html           interface 3D completa (Three.js, sem build)
â”‚   â”œâ”€â”€ esp32/
â”‚   â”‚   â”œâ”€â”€ sentinel_edge.ino    firmware do sensor fÃ­sico
â”‚   â”‚   â”œâ”€â”€ diagram.json         diagrama do circuito (Wokwi)
â”‚   â”‚   â””â”€â”€ wokwi.toml           configuraÃ§Ã£o da simulaÃ§Ã£o
â”‚   â”œâ”€â”€ vision/
â”‚   â”‚   â””â”€â”€ detector_focos.py    detecÃ§Ã£o de focos via OpenCV
â”‚   â””â”€â”€ agent/
â”‚       â”œâ”€â”€ fusao_agente.py      agente de fusÃ£o com RAG
â”‚       â””â”€â”€ base_conhecimento.json
â””â”€â”€ README.md
```

---

## â–¶ï¸ Como Executar

### ðŸŒ 1. Interface 3D (globo HUD)

> Three.js usa ES modules â€” nÃ£o abre com duplo clique, requer servidor local.

```bash
cd src/web
py -m http.server 8000
# Abrir: http://localhost:8000
```

Para ativar o laudo por IA: obtenha uma chave gratuita em [aistudio.google.com](https://aistudio.google.com), cole na barra **GEMINI KEY** no topo da interface e clique **OK**.

---

### ðŸ”Œ 2. NÃ³ de Solo (ESP32) â€” SimulaÃ§Ã£o Wokwi

```
1. Acesse https://wokwi.com â†’ New Project â†’ ESP32
2. Cole src/esp32/sentinel_edge.ino no editor
3. Cole src/esp32/diagram.json na aba "diagram"
4. Crie libraries.txt com o conteÃºdo do arquivo correspondente
5. Inicie a simulaÃ§Ã£o e gire o potenciÃ´metro (MQ-2) para simular fumaÃ§a
```

---

### ðŸ 3. VisÃ£o Computacional

```bash
cd src/vision
pip install opencv-python numpy
python detector_focos.py --demo
```

---

### ðŸ¤– 4. Agente de FusÃ£o + RAG

```bash
cd src/agent
pip install anthropic        # opcional; sem chave roda em modo offline
python fusao_agente.py
```

---

## ðŸ› ï¸ Tecnologias Utilizadas

| Camada | Tecnologias |
|--------|-------------|
| **Interface 3D** | Three.js r160, OrbitControls, GLSL shaders, HTML/CSS/JS puro |
| **IA Generativa** | Gemini 2.5 Flash (Google AI Studio), Google Search grounding |
| **VisÃ£o Computacional** | Python 3, OpenCV, NumPy |
| **IoT / Edge** | ESP32, DHT22, MQ-2, C++ (Arduino), MQTT, Wokwi |
| **Dados Orbitais** | NASA FIRMS API (VIIRS SNPP NRT) |
| **RAG** | LangChain, base de conhecimento JSON (protocolos INPE/Defesa Civil) |
| **Mapas** | Carto Dark Tiles (sem API key) |

---

## ðŸŽ¥ DemonstraÃ§Ã£o

ðŸŽ¬ VÃ­deo: **[INSERIR LINK]**

ðŸ”— RepositÃ³rio: [github.com/EnricoDomenico/sentinel-orbit-gs1](https://github.com/EnricoDomenico/sentinel-orbit-gs1)

---

## ðŸ“„ DocumentaÃ§Ã£o

PDF de entrega e imagens adicionais disponÃ­veis em `docs/`.

---

<div align="center">
<sub>Desenvolvido para a Global Solution 2026.1 â€” FIAP Â· GraduaÃ§Ã£o em IA</sub>
</div>

