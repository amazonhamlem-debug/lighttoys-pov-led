/*
 * Button Control Module Implementation
 */

#include "buttons.h"

ButtonController buttonController;

void ButtonController::begin() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    lastState = digitalRead(BUTTON_PIN);
    lastStateChangeTime = millis();
    
    #if DEBUG_ENABLE
    Serial.println("[BUTTON] Initialized on pin " + String(BUTTON_PIN));
    #endif
}

void ButtonController::update() {
    currentState = digitalRead(BUTTON_PIN);
    unsigned long currentTime = millis();
    
    // Debounce logic
    if (currentState != lastState) {
        lastDebounceTime = currentTime;
    }
    
    if ((currentTime - lastDebounceTime) > BUTTON_DEBOUNCE_MS) {
        if (currentState != lastState) {
            lastState = currentState;
            lastStateChangeTime = currentTime;
            
            if (currentState == LOW) {  // Button pressed
                lastPressTime = currentTime;
                lastEvent = BUTTON_SHORT_PRESS;  // Default to short press
            } else {  // Button released
                unsigned long pressDuration = currentTime - lastPressTime;
                
                if (pressDuration >= BUTTON_LONG_PRESS_MS) {
                    lastEvent = BUTTON_LONG_PRESS;
                } else if (pressDuration >= 50) {
                    lastEvent = BUTTON_SHORT_PRESS;
                }
            }
        }
    }
}

ButtonController::ButtonEvent ButtonController::getEvent() {
    ButtonEvent event = lastEvent;
    lastEvent = BUTTON_NONE;  // Clear event after reading
    return event;
}
