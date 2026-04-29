#include <Arduino.h>

const int BUTTON_PIN = 4; 
float t = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP); 
}

void loop() {
  bool isAnomaly = (digitalRead(BUTTON_PIN) == LOW);
  
  float freq = isAnomaly ? 15.0 : 5.0;
  float noise = random(-100, 100) / 500.0;
  float vibration = sin(2 * PI * freq * t) + noise;

  if (isAnomaly) {
    vibration += (random(-50, 50) / 100.0); 
  }

  Serial.println(vibration, 4);

  t += 0.01;
  if (t > 100) t = 0;
  
  delay(10); 
}