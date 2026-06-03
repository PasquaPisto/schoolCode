#include "Car.h"

Car::Car(String carModel) {
    model = carModel;
    speed = 0;
    maxSpeed = 260;
}

void Car::accelerate() {
    if (speed < maxSpeed) {
        speed += 10;

        if (speed > maxSpeed) {
            speed = maxSpeed;
        }
    }
}

void Car::brake() {
    if (speed > 0) {
        speed -= 10;

        if (speed < 0) {
            speed = 0;
        }
    }
}

int Car::getSpeed() {
    return speed;
}

int Car::getMaxSpeed() {
    return maxSpeed;
}

String Car::getModel() {
    return model;
}