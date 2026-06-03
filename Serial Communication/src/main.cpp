#include <Arduino.h>

void setup() {
    pinMode(8, OUTPUT);
    Serial.begin(9600);
}

void loop() {
    if (Serial.available() > 0) {
        char c = Serial.read();

        if (c == '1') {
            digitalWrite(8, HIGH);
        }
        else if (c == '0') {
            digitalWrite(8, LOW);
        }
    }
}