#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

class Button {
private:
    int pin;
    int buttonState;
    int lastButtonState;
    unsigned long lastDebounceTime;

public:
    Button(int pin);
    bool debounce();
};

#endif
