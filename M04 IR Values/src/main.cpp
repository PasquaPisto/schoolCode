#include <Arduino.h>

const uint8_t IR1_PIN = 11;   // Digital pin for IR1
int IR1 = 0;                  // Variable to store the input state

void setup() {
    pinMode(IR1_PIN, INPUT);  // Configure pin 11 as input
    Serial.begin(9600);       // Start serial communication
}

void loop() {
    IR1 = digitalRead(IR1_PIN);   // Read digital input from pin 11
    Serial.print("IR1 = ");
    Serial.println(IR1);          // Print the value (0 or 1)

    delay(100);
}