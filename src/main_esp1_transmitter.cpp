#include <Arduino.h>

const int BUTTON_PIN = 4;
float t = 0;

void setup() {
  Serial.begin(115200); 
  
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("ESP32_1 (Generator) is ready!");
}

void loop() {
  bool isAnomaly = (digitalRead(BUTTON_PIN) == LOW);
  float freq = isAnomaly ? 15.0 : 5.0;
  float vibration = sin(2 * PI * freq * t) + (random(-100, 100) / 500.0);
  if (isAnomaly) vibration += (random(-50, 50) / 100.0);

  // Serial2.write((uint8_t*)&vibration, sizeof(vibration));
  Serial2.println(vibration, 4);

  if (isAnomaly) Serial.print("[ANOMALY] ");
  else Serial.print("[NORMAL]  ");
  Serial.print("Vibration: ");
  Serial.println(vibration, 4);

  t += 0.01;
  if (t > 100) t = 0;
  delay(10);
}