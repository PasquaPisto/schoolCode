#include "TrafficLight.h"

TrafficLight::TrafficLight(int pinGreen, int pinOrange, int pinRed) {
    pins[0] = pinGreen;
    pins[1] = pinOrange;
    pins[2] = pinRed;
}

void TrafficLight::begin() {
    for (int i = 0; i < 3; i++) {
        pinMode(pins[i], OUTPUT);
        digitalWrite(pins[i], LOW);
    }
}

void TrafficLight::allOff() {
    for (int i = 0; i < 3; i++) {
        digitalWrite(pins[i], LOW);
    }
}

void TrafficLight::setGreen() {
    allOff();
    digitalWrite(pins[0], HIGH);
}

void TrafficLight::setOrange() {
    allOff();
    digitalWrite(pins[1], HIGH);
}

void TrafficLight::setRed() {
    allOff();
    digitalWrite(pins[2], HIGH);
}