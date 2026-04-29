#include <SPI.h>
#include "model_data.h" 
#include <EloquentTinyML.h>

#define NUMBER_OF_INPUTS 20
#define NUMBER_OF_OUTPUTS 1
#define TENSOR_ARENA_SIZE 16*1024
#define BOARD_LED 2

Eloquent::TinyML::TfLite<NUMBER_OF_INPUTS, NUMBER_OF_OUTPUTS, TENSOR_ARENA_SIZE> ml;

float input_buffer[NUMBER_OF_INPUTS];
float incoming_vibration;

void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17);

  pinMode(BOARD_LED, OUTPUT);
  digitalWrite(BOARD_LED, LOW);

  if (!ml.begin(model_tflite)) {
    Serial.println("Cannot initialize model!");
    while (1) {
        digitalWrite(BOARD_LED, HIGH); delay(1000);
        digitalWrite(BOARD_LED, LOW); delay(1000);
    }
  }

  SPI.begin();
  SPI.setClockDivider(SPI_CLOCK_DIV16);
  pinMode(5, OUTPUT); 
  digitalWrite(5, HIGH);
  Serial.println("AI Gateway Ready");
}

void sendToUno(byte data) {
  Serial.println("--- Sending SPI to Uno ---"); 
  digitalWrite(5, LOW);    
  delayMicroseconds(50);     
  SPI.transfer(data);       
  delayMicroseconds(50);    
  digitalWrite(5, HIGH);    
}

bool isBufferFull = false;
int initial_fill_count = 0;

void loop() {
  if (Serial2.available()) {
    String incoming_str = Serial2.readStringUntil('\n');
    incoming_vibration = incoming_str.toFloat();

    for (int i = 0; i < NUMBER_OF_INPUTS - 1; i++) {
      input_buffer[i] = input_buffer[i + 1];
    }
    
    input_buffer[NUMBER_OF_INPUTS - 1] = incoming_vibration;

    if (!isBufferFull) {
      initial_fill_count++;
      if (initial_fill_count >= NUMBER_OF_INPUTS) {
        isBufferFull = true;
      }
    }

    if (isBufferFull) {
      float prediction = ml.predict(input_buffer);
      
      byte result = (prediction > 0.5) ? 1 : 0; 

      if (result == 1) {
        digitalWrite(BOARD_LED, HIGH);
      } else {
        digitalWrite(BOARD_LED, LOW);
      }

      sendToUno(result);

      Serial.print("Vib: ");
      Serial.print(incoming_vibration);
      Serial.print(" | Prediction: ");

      if (result == 1) {
        Serial.println("ANOMALY DETECTED");
      } else {
        Serial.println("NORMAL");
      }
    }
  }
}