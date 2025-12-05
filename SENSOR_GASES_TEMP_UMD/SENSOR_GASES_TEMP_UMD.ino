#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// ====================== CONFIG Wi-Fi ======================
const char* ssid = "CE370_SENAI";
const char* password = "ac3ce7ss0";

// ====================== API ======================
const char* serverURL = "http://10.141.128.72/TCC_SAFE_ZONE_FINAL/CONTROLLER/controller_historico.php?acao=inserir";

// ====================== MQ-135 ======================
#define MQ135_AO 34
const int LIMIAR_BAIXO = 1500;
const int LIMIAR_MEDIO = 2000;
const int LIMIAR_ALTO  = 2500;

// ====================== DHT11 ======================
#define DHTPIN 23
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ====== INTERVALO DE ENVIO (AQUI VOCÊ REDUZ O DELAY) ======
unsigned long intervalo = 3000;  // 3 segundos
unsigned long ultimoEnvio = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();

  // Conectar Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectado!");
}

void loop() {

  if (millis() - ultimoEnvio >= intervalo) {
    ultimoEnvio = millis();  // Atualiza o timer

    if (WiFi.status() == WL_CONNECTED) {

      HTTPClient http;

      // ====================== MQ-135 ======================
      int valorAnalogico = analogRead(MQ135_AO);

      String nivel = "Muito Alto";
      if (valorAnalogico < LIMIAR_BAIXO) nivel = "Baixo";
      else if (valorAnalogico < LIMIAR_MEDIO) nivel = "Médio";
      else if (valorAnalogico < LIMIAR_ALTO) nivel = "Alto";

      Serial.printf("MQ-135: %d | Nivel = %s\n", valorAnalogico, nivel.c_str());

      http.begin(serverURL);
      http.addHeader("Content-Type", "application/json");

      String jsonGases = "{\"id_sensor\":18,\"dados\":" + String(valorAnalogico) +
                         ",\"unidade_medida\":\"" + nivel + "\"}";

      int resp = http.POST(jsonGases);
      Serial.println(resp > 0 ? "MQ-135 enviado!" : "Erro MQ-135!");
      http.end();


      // ====================== DHT11 ======================
      float umidade = dht.readHumidity();
      float temperatura = dht.readTemperature();

      if (!isnan(umidade) && !isnan(temperatura)) {

        // ---- Temperatura ----
        http.begin(serverURL);
        http.addHeader("Content-Type", "application/json");

        String jsonTemp = "{\"id_sensor\":13,\"dados\":" + String(temperatura) +
                          ",\"unidade_medida\":\"°C\"}";

        resp = http.POST(jsonTemp);
        Serial.println(resp > 0 ? "Temperatura enviada!" : "Erro Temp!");
        http.end();

        // ---- Umidade ----
        http.begin(serverURL);
        http.addHeader("Content-Type", "application/json");

        String jsonUmi = "{\"id_sensor\":14,\"dados\":" + String(umidade) +
                         ",\"unidade_medida\":\"%\"}";

        resp = http.POST(jsonUmi);
        Serial.println(resp > 0 ? "Umidade enviada!" : "Erro Umidade!");
        http.end();
      }

    } else {
      Serial.println("Wi-Fi desconectado! Reconectando...");
      WiFi.begin(ssid, password);
    }
  }
}
