#include <Arduino.h>
#include <avr/io.h>
#include <avr/interrupt.h>

volatile byte receivedData = 0;
volatile bool dataReady = false;

void setup() {
  DDRB |= (1 << DDB0); 
  
  DDRB |= (1 << DDB4); 

  SPCR |= (1 << SPE) | (1 << SPIE); 
  sei(); 

  Serial.begin(115200);
  Serial.println("UNO SPI Slave Ready (SCK Fixed)");
}

ISR(SPI_STC_vect) {
  receivedData = SPDR;
  dataReady = true;
}

void loop() {
  if (dataReady) {
    if (receivedData == 1) {
      PORTB |= (1 << PORTB0);
      Serial.println("ALARM: Machine Fault!");
    } else {
      PORTB &= ~(1 << PORTB0); 
      Serial.println("System Normal");
    }
    dataReady = false;
  }
}