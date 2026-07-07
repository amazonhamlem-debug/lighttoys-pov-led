/*
 * Visual Effects Module
 * Generates built-in LED effects (Rainbow, Fire, Confetti, etc.)
 */

#ifndef EFFECTS_H
#define EFFECTS_H

#include <Arduino.h>
#include "config.h"
#include "leds.h"

class EffectsEngine {
public:
    enum EffectType {
        EFFECT_RAINBOW = 0,
        EFFECT_FIRE = 1,
        EFFECT_CONFETTI = 2,
        EFFECT_STROBE = 3,
        EFFECT_CHASE = 4,
        EFFECT_TWINKLE = 5,
        EFFECT_FADE = 6,
        EFFECT_SPARKLE = 7,
        EFFECT_BREATHING = 8,
        EFFECT_SOLID = 9
    };

    void begin();
    void update();

    // Effect control
    void setEffect(EffectType effect);
    void setColor(uint8_t r, uint8_t g, uint8_t b);
    void setSpeed(uint8_t speed);
    void setBrightness(uint8_t brightness);

    // Get current effect
    EffectType getCurrentEffect() const { return currentEffect; }

private:
    EffectType currentEffect = EFFECT_RAINBOW;
    uint8_t speed = 100;
    uint8_t brightness = 200;
    LEDController::RGB solidColor = LEDController::RGB(255, 0, 0);

    // Effect state
    uint8_t rainbowHue = 0;
    uint8_t fireValues[NUM_LEDS];
    unsigned long lastUpdateTime = 0;

    // Effect functions
    void updateRainbow();
    void updateFire();
    void updateConfetti();
    void updateStrobe();
    void updateChase();
    void updateTwinkle();
    void updateFade();
    void updateSparkle();
    void updateBreathing();
    void updateSolid();
};

extern EffectsEngine effectsEngine;

#endif // EFFECTS_H
