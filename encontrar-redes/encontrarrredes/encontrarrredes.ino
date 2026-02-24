#include "WiFi.h"

// No ESP32-C3 Super Mini, o LED interno está no GPIO 8
#define LED_PIN 8

void setup() {
  // Inicializa a comunicação série a 115200 bps
  Serial.begin(115200);
  
  // Configura o LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Apaga o LED (Active Low no Super Mini)

  // Configura o WiFi em modo Estação (STA)
  WiFi.mode(WIFI_STA);
  
  // Desliga de qualquer rede anterior para garantir um scan limpo
  WiFi.disconnect();
  
  delay(1000);
  Serial.println("--- Analisador WiFi Iniciado ---");
}

void loop() {
  Serial.println("\nA iniciar varrimento...");
  
  // Pisca o LED para indicar atividade
  digitalWrite(LED_PIN, LOW); 
  
  // Executa o scan (síncrono)
  int n = WiFi.scanNetworks();
  
  digitalWrite(LED_PIN, HIGH); // Apaga o LED após o scan

  if (n == 0) {
    Serial.println("Nenhuma rede encontrada.");
  } else {
    // Cabeçalho para o browser saber quantas redes vêm aí
    Serial.print(n);
    Serial.println(" redes encontradas:");
    
    for (int i = 0; i < n; ++i) {
      /* FORMATO DE ENVIO PARA O HTML:
         ID: SSID [MAC] (RSSI dBm) Ch:Canal [Segurança]
      */
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" [");
      Serial.print(WiFi.BSSIDstr(i)); // Endereço MAC do Router
      Serial.print("] (");
      Serial.print(WiFi.RSSI(i));    // Força do sinal
      Serial.print(" dBm) Ch:");
      Serial.print(WiFi.channel(i)); // Canal (1-13)
      
      // Verifica o tipo de segurança
      String authType;
      switch (WiFi.encryptionType(i)) {
        case WIFI_AUTH_OPEN: authType = "Aberta"; break;
        case WIFI_AUTH_WEP:  authType = "WEP"; break;
        case WIFI_AUTH_WPA_PSK:  authType = "WPA"; break;
        case WIFI_AUTH_WPA2_PSK: authType = "WPA2"; break;
        case WIFI_AUTH_WPA_WPA2_PSK: authType = "WPA/WPA2"; break;
        case WIFI_AUTH_WPA2_ENTERPRISE: authType = "WPA2-Ent"; break;
        case WIFI_AUTH_WPA3_PSK: authType = "WPA3"; break;
        case WIFI_AUTH_WPA2_WPA3_PSK: authType = "WPA2/WPA3"; break;
        default: authType = "Desconhecida";
      }
      
      Serial.print(" [");
      Serial.print(authType);
      Serial.println("]");
      
      delay(20); // Pequeno delay para não sobrecarregar o buffer série
    }
  }

  // Aguarda 5 segundos para não stressar o chip de rádio
  Serial.println("\nA aguardar 5 segundos...");
  delay(5000);
}