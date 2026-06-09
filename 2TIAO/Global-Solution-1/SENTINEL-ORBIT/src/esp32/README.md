# src/esp32/ — Nó de Solo (Edge/IoT)

Firmware para ESP32 com DHT22 (temperatura/umidade) e MQ-2 (fumaça). Processa
e classifica na borda; só transmite quando há anomalia; publica via MQTT.

## Simular no Wokwi
1. https://wokwi.com → New Project → ESP32
2. Cole `sentinel_edge.ino`, `diagram.json` e crie `libraries.txt`
3. Inicie e gire o potenciômetro (MQ-2) para simular fumaça
