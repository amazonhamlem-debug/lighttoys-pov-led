/*
 * Button Control Module
 * Handles multi-function button interactions
 */

#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>
#include "config.h"

class ButtonController {
public:
    enum ButtonEvent {
        BUTTON_NONE = 0,
        BUTTON_SHORT_PRESS = 1,
        BUTTON_LONG_PRESS = 2,
        BUTTON_DOUBLE_TAP = 3
    };

    void begin();
    void update();  // Call frequently

    // Get button event
    ButtonEvent getEvent();
    bool isPressed() const { return currentState == HIGH; }

private:
    uint8_t lastState = LOW;
    uint8_t currentState = LOW;
    unsigned long lastStateChangeTime = 0;
    unsigned long lastDebounceTime = 0;
    unsigned long lastPressTime = 0;
    ButtonEvent lastEvent = BUTTON_NONE;
    
    uint8_t debounceCounter = 0;
    uint8_t doubleTapCounter = 0;
};

extern ButtonController buttonController;

#endif // BUTTONS_H
