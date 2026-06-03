#ifndef CAR_H
#define CAR_H

#include <Arduino.h>

class Car {
private:
    String model;
    int speed;
    int maxSpeed;

public:
    Car(String carModel);

    void accelerate();
    void brake();

    int getSpeed();
    int getMaxSpeed();
    String getModel();
};

#endif