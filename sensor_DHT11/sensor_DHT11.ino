#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// Configurar o Wi-Fi
const char* ssid = "CE370_SENAI";
const char* password = "ac3ce7ss0";

// API correta
const char* serverURL = "http://10.141.128.22/TCC_SAFE_ZONE_FINAL/CONTROLLER/controller_historico.php?acao=inserir";

// Sensor DHT11
#define DHTPIN 23
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  delay(1000);
  dht.begin();

  // Conexão Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Conectando Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectado com sucesso!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    // DHT11
    float umidade = dht.readHumidity();
    float temperatura = dht.readTemperature();

    if (isnan(umidade) || isnan(temperatura)) {
      Serial.println("Erro ao ler o DHT11");
    } else {
      Serial.println("Temperatura (°C): " + String(temperatura));
      Serial.println("Umidade (%): " + String(umidade));

      HTTPClient http;

      // ---- Envia a temperatura ----
      http.begin(serverURL);
      http.addHeader("Content-Type", "application/json");

      String jsonTemperatura = "{";
      jsonTemperatura += "\"id_sensor\":13,";   //ID do sensor de Temperatura no meu banco
      jsonTemperatura += "\"dados\":\"" + String(temperatura) + "\",";
      jsonTemperatura += "\"unidade_medida\":\"°C\"}";

      
      int httpResponse = http.POST(jsonTemperatura);

      if (httpResponse > 0) {
        Serial.println("Temperatura enviada com sucesso!");
        Serial.println(http.getString());
      } else {
        Serial.print("Erro ao enviar a temperatura! Código: ");
        Serial.println(httpResponse);
      }

      http.end();
      delay(1000);

      // ---- Enviar umidade ----
      http.begin(serverURL);
      http.addHeader("Content-Type", "application/json");

    
      String jsonUmidade = "{";
      jsonUmidade += "\"id_sensor\":14,";   //ID do sensor de Umidade no meu banco
      jsonUmidade += "\"dados\":\"" + String(umidade) + "\",";
      jsonUmidade += "\"unidade_medida\":\"%\"}";

      
      httpResponse = http.POST(jsonUmidade);

      if (httpResponse > 0) {
        Serial.println("Umidade enviada com sucesso!");
        Serial.println(http.getString());
      } else {
        Serial.print("Erro ao enviar a umidade! Código: ");
        Serial.println(httpResponse);
      }

      http.end();
      delay(1000);
    }
  } else {
    Serial.println("Wi-Fi desconectado. Tentando reconectar...");
    WiFi.begin(ssid, password);
  }

  delay(30000); // Aguarda 30 segundos
}
