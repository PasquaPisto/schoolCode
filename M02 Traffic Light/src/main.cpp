#include <Arduino.h>
#include "Button.h"
#include "TrafficLight.h"

// Crossing states
#define STATE_CARS_GO       0  // cars green, pedestrians red
#define STATE_CARS_SLOW     1  // cars orange, pedestrians red
#define STATE_PEDS_GO       2  // cars red, pedestrians green
#define STATE_PEDS_BUFFER   3  // cars red, pedestrians red (buffer before cars go again)

// Durations for each state (ms)
const unsigned long durations[] = {
    5000,   // cars green
    2000,   // cars orange
    5000,   // pedestrians green
    1000    // buffer
};

// right = car traffic light (green=12, orange=7, red=5)
// left  = pedestrian traffic light (green=13, orange=8, red=6)
TrafficLight* carLight;
TrafficLight* pedLight;
Button* s1;

int crossingState = STATE_CARS_GO;
unsigned long lastChange = 0;
bool buttonPressed = false;

void applyState() {
    switch (crossingState) {
        case STATE_CARS_GO:
            carLight->setGreen();
            pedLight->setRed();
            break;
        case STATE_CARS_SLOW:
            carLight->setOrange();
            pedLight->setRed();
            break;
        case STATE_PEDS_GO:
            carLight->setRed();
            pedLight->setGreen();
            break;
        case STATE_PEDS_BUFFER:
            carLight->setRed();
            pedLight->setRed();
            break;
    }
}

void setup() {
    Serial.begin(9600);

    carLight = new TrafficLight(12, 7, 5);
    pedLight = new TrafficLight(13, 8, 6);
    s1 = new Button(2);

    carLight->begin();
    pedLight->begin();

    // Start with cars going
    crossingState = STATE_CARS_GO;
    applyState();
    lastChange = millis();
}

void loop() {
    // Button press requests a crossing — only triggers during STATE_CARS_GO
    if (s1->debounce()) {
        buttonPressed = true;
        Serial.println("Crossing requested");
    }

    unsigned long now = millis();

    if ((now - lastChange) >= durations[crossingState]) {
        // Advance to next state
        if (crossingState == STATE_CARS_GO) {
            // Only proceed if button was pressed
            if (buttonPressed) {
                crossingState = STATE_CARS_SLOW;
                buttonPressed = false;
            } else {
                // No request, reset timer and stay green
                lastChange = now;
                return;
            }
        } else {
            crossingState = (crossingState + 1) % 4;
        }

        applyState();
        lastChange = now;
        Serial.print("State: ");
        Serial.println(crossingState);
    }
}
