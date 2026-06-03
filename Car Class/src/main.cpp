#include <Arduino.h>
#include "Car.h"

Car* car1 = new Car("Ferrari");
Car* car2 = new Car("Lamborghini");
Car* car3 = new Car("Bugatti");

Car* cars[] = { car1, car2, car3 };

int currentCarIndex = 0;
int numberOfCars = 3;

void printCurrentCar() {
    Serial.println("---- Selected Car ----");

    Serial.print("Car number: ");
    Serial.println(currentCarIndex + 1);

    Serial.print("Model: ");
    Serial.println(cars[currentCarIndex]->getModel());

    Serial.print("Max speed: ");
    Serial.print(cars[currentCarIndex]->getMaxSpeed());
    Serial.println(" km/h");

    Serial.println("----------------------");
    Serial.println();
}

void nextCar() {
    currentCarIndex++;

    if (currentCarIndex >= numberOfCars) {
        currentCarIndex = 0;
    }

    printCurrentCar();
}

void previousCar() {
    currentCarIndex--;

    if (currentCarIndex < 0) {
        currentCarIndex = numberOfCars - 1;
    }

    printCurrentCar();
}

void setup() {
    Serial.begin(9600);
    delay(1000);

    currentCarIndex = 0;
}

void loop() {
    if (Serial.available() > 0) {
        char command = Serial.read();

        if (command == 'S' || command == 's') {
            currentCarIndex = 0;
            printCurrentCar();
        }
        else if (command == 'N' || command == 'n') {
            nextCar();
        }
        else if (command == 'P' || command == 'p') {
            previousCar();
        }
    }
}