#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h" 

// Configurar o Wi-Fi
const char* ssid = "CE370_SENAI";
const char* password = "ac3ce7ss0";

// API
const char* serverURL = "http://10.141.128.37/TCC_SAFE_ZONE_FINAL/CONTROLLER/controller_historico.php?acao=inserir";

// Configuração do sensor ultrassônico
int TRIG = 5;
int ECHO = 18;
float distancia;

void setup() {
  Serial.begin(9600); 
  delay(1000); // tempo para o monitor serial conectar

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // conexão Wi-Fi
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
    // Disparo do ultrassônico
    digitalWrite(TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG, LOW);


    // Calcula a distância
    distancia = pulseIn(ECHO, HIGH) / 58.0;

    if (isnan(distancia)) {
      Serial.println("Falha ao ler os dados do sensor ultrassônico!");
    } else {
      Serial.println("Distância medida: " + String(distancia) + " cm");

      HTTPClient http;

      // Enviar dados da distância (em cm) para o sensor de id 2
      http.begin(serverURL);
      http.addHeader("Content-Type", "application/json");

      String jsonDistancia = "{";
      jsonDistancia += "\"id_sensor\":15,";
      jsonDistancia += "\"dados\":" + String(distancia) + ",";
      jsonDistancia += "\"unidade_medida\":\"cm\"}";


      int httpResponse = http.POST(jsonDistancia);

      if (httpResponse > 0) {
        Serial.println("Distância enviada com sucesso!");
        Serial.println(http.getString());
      } else {
        Serial.print("Erro ao enviar a distância! Código: ");
        Serial.println(httpResponse);
      }

      http.end();
    }
  } else {
    Serial.println("Wi-Fi desconectado. Tentando reconectar...");
    WiFi.begin(ssid, password);
  }

  delay(30000); // aguarda 30 segundos
}
