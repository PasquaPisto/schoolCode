#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

#include <Arduino.h>

class TrafficLight {
private:
    int pins[3];

public:
    TrafficLight(int pinGreen, int pinOrange, int pinRed);
    void begin();
    void allOff();
    void setGreen();
    void setOrange();
    void setRed();
};

#endif