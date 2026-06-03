#include "Button.h"

Button::Button(int pin) : pin(pin), buttonState(LOW), lastButtonState(LOW), lastDebounceTime(0) {
    pinMode(pin, INPUT);
}

bool Button::debounce() {
    int reading = digitalRead(pin);
    bool pressed = false;

    if (reading != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > 50) {
        if (reading != buttonState) {
            buttonState = reading;
            if (buttonState == HIGH) {
                pressed = true;
            }
        }
    }

    lastButtonState = reading;
    return pressed;
}
