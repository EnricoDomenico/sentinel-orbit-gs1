# FIAP - Faculdade de Informática e Administração Paulista

<p align="center">
<a href="https://www.fiap.com.br/">
  <img src="../../assets/logo-fiap.png"
       alt="FIAP - Faculdade de Informática e Administração Paulista"
       width="40%">
</a>
</p>

<br>

# SENTINEL·ORBIT — Sistema de Detecção Orbital de Incêndios

## Grupo: SentinelOrbit

## 👨‍🎓 Integrantes:
- Enrico — RM561352
- Daniel — RM564440
- Ednilton — RM566069
- Davi — RM566336

## 👩‍🏫 Professores:
### Tutor(a)
- A preencher
### Coordenador(a)
- <a href="https://www.linkedin.com/in/andregodoichiovato/">Nome do Coordenador</a>


## 📜 Descrição

O **SENTINEL·ORBIT** é um sistema de monitoramento orbital de incêndios em tempo real que funde dados de satélites NASA (VIIRS SNPP via FIRMS API) com sensores de solo (ESP32) e visão computacional para gerar laudos operacionais automatizados com IA generativa (Gemini 2.5 Flash).

A interface principal é um globo 3D interativo estilo HUD (heads-up display) onde focos de calor detectados por satélite aparecem como marcadores pulsantes sobre o planeta. Ao clicar num foco, o sistema executa uma sequência de animação Tony Stark: os pontos de continente ao redor do local se afastam suavemente, a câmera dá zoom no ponto e o sistema exibe o nome do país/região com laudo gerado por IA da Defesa Civil, confiança orbital, temperatura de brilho em K/°C, FRP em Megawatts, status do sensor de solo e notícias recentes buscadas via Google Search grounding.

O projeto integra quatro camadas tecnológicas: detecção orbital (NASA FIRMS), sensor físico de fumaça/temperatura (ESP32 + DHT22 + MQ-2), visão computacional (Python/OpenCV para análise de imagens de câmeras de campo) e agente de fusão com RAG (LangChain + Gemini) que consolida as quatro fontes para emitir alertas de nível OBSERVAÇÃO → ATENÇÃO → ALERTA → EMERGÊNCIA.


## 📁 Estrutura de pastas

```
SENTINEL-ORBIT/
├── web/        Site do globo 3D (Three.js, HTML/CSS/JS puro, sem build)
├── esp32/      Código do sensor físico (C++ / Arduino IDE)
├── vision/     Visão computacional Python (OpenCV + análise de fumaça)
├── agent/      Agente de fusão com RAG (LangChain + Gemini API)
├── docs/       Documentação, diagramas e PDF de entrega
└── assets/     Imagens geradas e recursos visuais
```


## 📎 Links e Observações

- **Demo ao vivo**: [a preencher — link do GitHub Pages ou vídeo de demonstração]
- **Vídeo pitch**: [a preencher]
- **Simulação ESP32 (Wokwi)**: [a preencher — link do projeto no Wokwi]
- Projeto aceita participar de competições FIAP.


## 🔧 Como executar o código

### Web (globo 3D)
```bash
cd SENTINEL-ORBIT/web
py -m http.server 8000
# Abrir: http://localhost:8000
# Colar chave Gemini (Google AI Studio) no campo GEMINI KEY para ativar laudo IA
```

### ESP32
- Abrir `esp32/` no Arduino IDE ou simular no Wokwi
- Requer: DHT22, sensor MQ-2, ESP32 DevKit

### Visão Computacional
```bash
cd SENTINEL-ORBIT/vision
pip install -r requirements.txt
python detect.py
```

### Agente RAG
```bash
cd SENTINEL-ORBIT/agent
pip install -r requirements.txt
# Configurar .env com GEMINI_API_KEY e FIRMS_MAP_KEY
python agent.py
```


## 🗃 Histórico de lançamentos

* 0.1.0 - 09/06/2026
    * POC do globo 3D com focos demo e integração Gemini 2.5 Flash
    * Animação de scatter (grãos de areia) e zoom por quaternion
    * Strip de imagens Tony Stark com tiles Carto Dark
    * Tooltips explicativos e temperatura em °C


## 📋 Licença

<img style="height:22px!important;margin-left:3px;vertical-align:text-bottom;" src="https://mirrors.creativecommons.org/presskit/icons/cc.svg?ref=chooser-v1"><img style="height:22px!important;margin-left:3px;vertical-align:text-bottom;" src="https://mirrors.creativecommons.org/presskit/icons/by.svg?ref=chooser-v1"><p xmlns:cc="http://creativecommons.org/ns#" xmlns:dct="http://purl.org/dc/terms/"><a property="dct:title" rel="cc:attributionURL" href="https://github.com/SabrinaOtoni/TEMPLATE-FIAP-GRAD-ON-IA">MODELO GIT FIAP</a> por <a rel="cc:attributionURL dct:creator" property="cc:attributionName" href="https://fiap.com.br">FIAP</a> está licenciado sobre <a href="http://creativecommons.org/licenses/by/4.0/?ref=chooser-v1" target="_blank" rel="license noopener noreferrer" style="display:inline-block;">Attribution 4.0 International</a>.</p>
