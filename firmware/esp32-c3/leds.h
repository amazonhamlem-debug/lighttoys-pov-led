/*
 * LED Control Module
 * Manages WS2812B LED strip communication
 */

#ifndef LEDS_H
#define LEDS_H

#include <Arduino.h>
#include "config.h"

class LEDController {
public:
    struct RGB {
        uint8_t r, g, b;
        RGB() : r(0), g(0), b(0) {}
        RGB(uint8_t _r, uint8_t _g, uint8_t _b) : r(_r), g(_g), b(_b) {}
    };

    // Initialization
    void begin();
    void end();

    // Basic control
    void setColor(uint16_t index, RGB color);
    void setColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
    void setColorWithGamma(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
    void setBrightness(uint8_t brightness);
    void show();
    void clear();

    // Batch operations
    void fill(RGB color);
    void fillRange(uint16_t start, uint16_t end, RGB color);

    // Get LED count
    uint16_t getNumLeds() const { return NUM_LEDS; }

    // Get current color
    RGB getColor(uint16_t index) const;

private:
    uint8_t brightness = 255;
    RGB leds[NUM_LEDS];
};

extern LEDController ledController;

#endif // LEDS_H
