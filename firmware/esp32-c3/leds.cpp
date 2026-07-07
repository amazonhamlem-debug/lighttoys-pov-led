/*
 * LED Control Module Implementation
 */

#include "leds.h"
#include <FastLED.h>

CLEDController* FastLED_ptr = nullptr;
LEDController ledController;

void LEDController::begin() {
    // Initialize FastLED
    FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(reinterpret_cast<CRGB*>(leds), NUM_LEDS)
        .setCorrection(TypicalSMD5050);
    
    FastLED.setBrightness(brightness);
    FastLED.show();
    
    #if DEBUG_ENABLE
    Serial.println("[LED] Initialized " + String(NUM_LEDS) + " LEDs on pin " + String(LED_PIN));
    #endif
}

void LEDController::end() {
    clear();
    show();
}

void LEDController::setColor(uint16_t index, RGB color) {
    if (index < NUM_LEDS) {
        leds[index] = color;
    }
}

void LEDController::setColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index < NUM_LEDS) {
        leds[index].r = r;
        leds[index].g = g;
        leds[index].b = b;
    }
}

void LEDController::setColorWithGamma(uint16_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index < NUM_LEDS) {
        leds[index].r = pgm_read_byte(&gamma8[r]);
        leds[index].g = pgm_read_byte(&gamma8[g]);
        leds[index].b = pgm_read_byte(&gamma8[b]);
    }
}

void LEDController::setBrightness(uint8_t bright) {
    brightness = bright;
    FastLED.setBrightness(brightness);
}

void LEDController::show() {
    FastLED.show();
}

void LEDController::clear() {
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        leds[i].r = 0;
        leds[i].g = 0;
        leds[i].b = 0;
    }
}

void LEDController::fill(RGB color) {
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        leds[i] = color;
    }
}

void LEDController::fillRange(uint16_t start, uint16_t end, RGB color) {
    for (uint16_t i = start; i < end && i < NUM_LEDS; i++) {
        leds[i] = color;
    }
}

LEDController::RGB LEDController::getColor(uint16_t index) const {
    if (index < NUM_LEDS) {
        return leds[index];
    }
    return RGB(0, 0, 0);
}
