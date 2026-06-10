/*
 * ============================================================
 *  SENTINEL-ORBIT  |  Nó de Solo (Camada Edge/IoT)
 * ============================================================
 *  Hardware (simulado no Wokwi):
 *    - ESP32 DevKit C v4
 *    - DHT22  -> temperatura + umidade        (pino 15)
 *    - MQ-2   -> gás/fumaça (potenciômetro)   (pino 34, ADC)
 *    - LED    -> indicador de alerta          (pino 2)
 *
 *  Disciplinas integradas:
 *    Cap 8  - Memória/Armazenamento em IoT  (buffer circular na borda)
 *    Cap 9  - Edge/Fog Computing + IoT na Nuvem (decisão local + MQTT)
 *    Cap 7  - Governança (só transmite dado relevante = privacidade/energia)
 *
 *  Conceito-chave (Edge Computing):
 *    O nó NÃO faz streaming bruto. Ele FILTRA, DECIDE e CLASSIFICA
 *    localmente, e só publica na nuvem (MQTT) quando há anomalia.
 *    Isso economiza banda e energia -- vital para sensores remotos.
 *
 *  Saída dupla:
 *    1) Serial (JSON) -- para inspeção e para colar no dashboard web
 *    2) MQTT  (broker público) -- prova de integração IoT->Nuvem real
 *
 *  Wokwi: https://wokwi.com  (Wi-Fi "Wokwi-GUEST" funciona na simulação)
 * ============================================================
 */


// ===================================================================
// 1. BIBLIOTECAS
// ===================================================================
#include <WiFi.h>          // conexão Wi-Fi do ESP32
#include <PubSubClient.h>  // protocolo MQTT (IoT -> Nuvem)
#include <DHT.h>           // sensor de temperatura e umidade DHT22


// ===================================================================
// 2. PINOS E CONFIGURAÇÕES DE HARDWARE
// ===================================================================
#define DHTPIN     15       // pino digital do DHT22
#define DHTTYPE    DHT22    // modelo do sensor
#define MQ2_PIN    34       // pino analógico do sensor MQ-2 (fumaça/gás)
#define LED_ALERTA 2        // LED vermelho de alerta

// --- Wi-Fi ---
const char* WIFI_SSID = "Wokwi-GUEST";   // rede virtual do Wokwi
const char* WIFI_PASS = "";

// --- MQTT (broker público gratuito) ---
const char* MQTT_BROKER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "sentinel/orbit/solo";   // tópico de publicação
const char* NODE_ID     = "NODE-BR-PARA-001";       // ID único do nó

// --- Geolocalização do nó (alinhado ao foco do globo 3D) ---
const float NODE_LAT = -3.50;   // latitude  - Amazônia/Pará
const float NODE_LON = -52.00;  // longitude - Amazônia/Pará


// ===================================================================
// 3. LIMIARES DE DETECÇÃO (Edge Intelligence)
//    Valores abaixo = normais. Acima = suspeita de incêndio.
// ===================================================================
const float LIMIAR_TEMP   = 45.0;    // graus Celsius
const int   LIMIAR_FUMACA = 1800;    // leitura ADC (escala 0 a 4095)


// ===================================================================
// 4. BUFFER CIRCULAR (Suavização de leituras na borda)
//    Armazena as últimas N amostras para evitar falsos positivos
//    por leituras espúrias do sensor.
// ===================================================================
const int N_AMOSTRAS = 5;
float bufTemp[N_AMOSTRAS];
int   bufFum[N_AMOSTRAS];
int   idx = 0;

unsigned long ultimoEnvio = 0;
const unsigned long INTERVALO_MIN = 3000;   // ms entre publicações MQTT

WiFiClient   espClient;
PubSubClient mqtt(espClient);
DHT          dht(DHTPIN, DHTTYPE);

// --- Calcula a média móvel das amostras ---
float mediaTemp() { float s=0; for(int i=0;i<N_AMOSTRAS;i++) s+=bufTemp[i]; return s/N_AMOSTRAS; }
int   mediaFum()  { long  s=0; for(int i=0;i<N_AMOSTRAS;i++) s+=bufFum[i];  return s/N_AMOSTRAS; }


// ===================================================================
// 5. INTELIGÊNCIA NA BORDA  —  Classificação de nível de alerta
//    Esta função roda LOCALMENTE no ESP32, sem precisar de servidor.
//    Retorna: OBSERVACAO / ATENCAO / ALERTA / EMERGENCIA
// ===================================================================
String classificarNivel(float t, int fum, int conf) {
  if (t >= LIMIAR_TEMP && fum >= LIMIAR_FUMACA) return "EMERGENCIA";
  if (conf >= 50)                               return "ALERTA";
  if (t >= LIMIAR_TEMP - 8 || fum >= LIMIAR_FUMACA - 400) return "ATENCAO";
  return "OBSERVACAO";
}


// ===================================================================
// 6. CONEXÃO WI-FI E MQTT
// ===================================================================
void conectarWiFi() {
  Serial.print("{\"log\":\"conectando WiFi\"}");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tent = 0;
  while (WiFi.status() != WL_CONNECTED && tent < 20) {
    delay(300);
    Serial.print(".");
    tent++;
  }
  if (WiFi.status() == WL_CONNECTED)
    Serial.println("{\"log\":\"WiFi OK\"}");
  else
    Serial.println("{\"log\":\"WiFi falhou - seguindo offline\"}");
}

void conectarMQTT() {
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  int tent = 0;
  while (!mqtt.connected() && tent < 3) {
    String cid = String(NODE_ID) + "-" + String(random(0xffff), HEX);
    if (mqtt.connect(cid.c_str())) {
      Serial.println("{\"log\":\"MQTT conectado ao broker\"}");
      return;
    }
    delay(800);
    tent++;
  }
}


// ===================================================================
// 7. SETUP  —  Inicialização (roda UMA vez ao ligar)
// ===================================================================
void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LED_ALERTA, OUTPUT);
  pinMode(MQ2_PIN, INPUT);

  // Pré-carrega o buffer com valores neutros
  for (int i = 0; i < N_AMOSTRAS; i++) {
    bufTemp[i] = 25.0;
    bufFum[i]  = 500;
  }

  Serial.println("{\"status\":\"SENTINEL-ORBIT edge node online\",\"node\":\"" + String(NODE_ID) + "\"}");
  conectarWiFi();
  if (WiFi.status() == WL_CONNECTED) conectarMQTT();
}


// ===================================================================
// 8. LOOP PRINCIPAL  —  Roda continuamente a cada 2 segundos
// ===================================================================
void loop() {
  // Mantém conexão MQTT ativa
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) conectarMQTT();
  mqtt.loop();

  // --- Lê sensores ---
  float t   = dht.readTemperature();
  float h   = dht.readHumidity();
  int   fum = analogRead(MQ2_PIN);

  // Substitui leitura inválida pela média do buffer
  if (isnan(t)) t = mediaTemp();
  if (isnan(h)) h = 50.0;

  // --- Atualiza buffer circular ---
  bufTemp[idx] = t;
  bufFum[idx]  = fum;
  idx = (idx + 1) % N_AMOSTRAS;

  float tF = mediaTemp();
  int   fF = mediaFum();

  // --- Decisão na borda (edge intelligence) ---
  bool anomalia = (tF >= LIMIAR_TEMP) || (fF >= LIMIAR_FUMACA);
  int  conf     = 0;
  if (tF >= LIMIAR_TEMP)   conf += 50;
  if (fF >= LIMIAR_FUMACA) conf += 50;
  String nivel = classificarNivel(tF, fF, conf);

  // --- Monta payload JSON (reusado em Serial + MQTT) ---
  char payload[280];
  snprintf(payload, sizeof(payload),
    "{\"node\":\"%s\",\"evento\":\"%s\",\"nivel\":\"%s\","
    "\"temp\":%.1f,\"umidade\":%.1f,\"fumaca_adc\":%d,"
    "\"confianca_local\":%d,\"lat\":%.2f,\"lon\":%.2f}",
    NODE_ID,
    anomalia ? "ANOMALIA_SOLO" : "OK",
    nivel.c_str(),
    tF, h, fF, conf, NODE_LAT, NODE_LON);

  // --- Publica MQTT apenas em anomalia (Governança: transmissão mínima) ---
  if (anomalia && (millis() - ultimoEnvio > INTERVALO_MIN)) {
    digitalWrite(LED_ALERTA, HIGH);         // acende LED vermelho
    Serial.println(payload);
    if (mqtt.connected()) mqtt.publish(MQTT_TOPIC, payload);  // IoT -> Nuvem
    ultimoEnvio = millis();
  } else {
    digitalWrite(LED_ALERTA, LOW);
    Serial.println(payload);               // heartbeat no Serial
  }

  delay(2000);   // espera 2 segundos para próxima leitura
}