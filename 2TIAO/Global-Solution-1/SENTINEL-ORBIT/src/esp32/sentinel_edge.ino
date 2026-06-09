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
 *    Isso economiza banda e energia — vital para sensores remotos.
 *
 *  Saída dupla:
 *    1) Serial (JSON) — para inspeção e para colar no dashboard web
 *    2) MQTT  (broker público) — prova de integração IoT->Nuvem real
 *
 *  Wokwi: https://wokwi.com  (Wi-Fi "Wokwi-GUEST" funciona na simulação)
 * ============================================================
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

// ---------------- Pinos ----------------
#define DHTPIN     15
#define DHTTYPE    DHT22
#define MQ2_PIN    34
#define LED_ALERTA 2

// ---------------- Wi-Fi / MQTT ----------------
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
const char* MQTT_BROKER = "broker.hivemq.com";   // broker público gratuito
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "sentinel/orbit/solo";  // publica aqui
const char* NODE_ID     = "NODE-BR-PARA-001";

// ---------------- Geolocalização do nó ----------------
const float NODE_LAT = -3.50;   // alinhado ao foco "Amazônia/Pará" do globo
const float NODE_LON = -52.00;

// ---------------- Limiares de borda ----------------
const float LIMIAR_TEMP   = 45.0;   // °C
const int   LIMIAR_FUMACA = 1800;   // ADC (0-4095)

// ---------------- Suavização (filtro de borda) ----------------
const int N_AMOSTRAS = 5;
float bufTemp[N_AMOSTRAS];
int   bufFum[N_AMOSTRAS];
int   idx = 0;

unsigned long ultimoEnvio = 0;
const unsigned long INTERVALO_MIN = 3000;

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHTPIN, DHTTYPE);

// ---------------- Helpers ----------------
float mediaTemp() { float s=0; for(int i=0;i<N_AMOSTRAS;i++) s+=bufTemp[i]; return s/N_AMOSTRAS; }
int   mediaFum()  { long  s=0; for(int i=0;i<N_AMOSTRAS;i++) s+=bufFum[i];  return s/N_AMOSTRAS; }

// Classifica o nível NO PRÓPRIO NÓ (edge intelligence)
String classificarNivel(float t, int fum, int conf) {
  if (t >= LIMIAR_TEMP && fum >= LIMIAR_FUMACA) return "EMERGENCIA";
  if (conf >= 50) return "ALERTA";
  if (t >= LIMIAR_TEMP - 8 || fum >= LIMIAR_FUMACA - 400) return "ATENCAO";
  return "OBSERVACAO";
}

void conectarWiFi() {
  Serial.print("{\"log\":\"conectando WiFi\"}");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tent = 0;
  while (WiFi.status() != WL_CONNECTED && tent < 20) { delay(300); Serial.print("."); tent++; }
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
    delay(800); tent++;
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LED_ALERTA, OUTPUT);
  pinMode(MQ2_PIN, INPUT);
  for (int i=0;i<N_AMOSTRAS;i++){ bufTemp[i]=25.0; bufFum[i]=500; }

  Serial.println("{\"status\":\"SENTINEL-ORBIT edge node online\",\"node\":\"" + String(NODE_ID) + "\"}");
  conectarWiFi();
  if (WiFi.status() == WL_CONNECTED) conectarMQTT();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) conectarMQTT();
  mqtt.loop();

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int fum = analogRead(MQ2_PIN);
  if (isnan(t)) t = mediaTemp();
  if (isnan(h)) h = 50.0;

  bufTemp[idx]=t; bufFum[idx]=fum; idx=(idx+1)%N_AMOSTRAS;
  float tF = mediaTemp();
  int   fF = mediaFum();

  bool anomalia = (tF >= LIMIAR_TEMP) || (fF >= LIMIAR_FUMACA);
  int conf = 0;
  if (tF >= LIMIAR_TEMP)  conf += 50;
  if (fF >= LIMIAR_FUMACA) conf += 50;
  String nivel = classificarNivel(tF, fF, conf);

  // Monta payload JSON único (reusado em Serial + MQTT)
  char payload[280];
  snprintf(payload, sizeof(payload),
    "{\"node\":\"%s\",\"evento\":\"%s\",\"nivel\":\"%s\",\"temp\":%.1f,"
    "\"umidade\":%.1f,\"fumaca_adc\":%d,\"confianca_local\":%d,"
    "\"lat\":%.2f,\"lon\":%.2f}",
    NODE_ID, anomalia ? "ANOMALIA_SOLO" : "OK", nivel.c_str(),
    tF, h, fF, conf, NODE_LAT, NODE_LON);

  if (anomalia && (millis() - ultimoEnvio > INTERVALO_MIN)) {
    digitalWrite(LED_ALERTA, HIGH);
    Serial.println(payload);
    if (mqtt.connected()) mqtt.publish(MQTT_TOPIC, payload);  // IoT -> Nuvem
    ultimoEnvio = millis();
  } else {
    digitalWrite(LED_ALERTA, LOW);
    // heartbeat de baixa prioridade só no Serial
    Serial.println(payload);
  }

  delay(2000);
}
