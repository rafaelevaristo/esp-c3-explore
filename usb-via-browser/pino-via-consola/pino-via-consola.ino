// No ESP32-C3 Super Mini, o LED costuma estar no pino 8
const int LED_PIN = 8; 

void setup() {
  // O C3 usa o USB nativo para Serial
  Serial.begin(115200);
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // No Super Mini, o LED costuma ser "Active Low" (HIGH = Desligado)
  
  Serial.println("ESP32-C3 Pronto! Envia '1' para ligar e '0' para desligar.");
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    
    if (command == '1') {
      digitalWrite(LED_PIN, LOW);  // Liga o LED
      Serial.println("LED LIGADO");
    } 
    else if (command == '0') {
      digitalWrite(LED_PIN, HIGH); // Desliga o LED
      Serial.println("LED DESLIGADO");
    }
  }
}