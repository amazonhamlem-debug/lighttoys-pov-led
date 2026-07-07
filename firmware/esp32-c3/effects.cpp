/*
 * Effects Engine Implementation
 */

#include "effects.h"

EffectsEngine effectsEngine;

void EffectsEngine::begin() {
    memset(fireValues, 0, NUM_LEDS);
    lastUpdateTime = millis();
    #if DEBUG_ENABLE
    Serial.println("[EFFECTS] Engine initialized");
    #endif
}

void EffectsEngine::update() {
    unsigned long currentTime = millis();
    if (currentTime - lastUpdateTime < (256 - speed) / 2) {
        return;  // Skip update if not enough time has passed
    }
    lastUpdateTime = currentTime;

    switch (currentEffect) {
        case EFFECT_RAINBOW:
            updateRainbow();
            break;
        case EFFECT_FIRE:
            updateFire();
            break;
        case EFFECT_CONFETTI:
            updateConfetti();
            break;
        case EFFECT_STROBE:
            updateStrobe();
            break;
        case EFFECT_CHASE:
            updateChase();
            break;
        case EFFECT_TWINKLE:
            updateTwinkle();
            break;
        case EFFECT_FADE:
            updateFade();
            break;
        case EFFECT_SPARKLE:
            updateSparkle();
            break;
        case EFFECT_BREATHING:
            updateBreathing();
            break;
        case EFFECT_SOLID:
            updateSolid();
            break;
    }
}

void EffectsEngine::setEffect(EffectType effect) {
    currentEffect = effect;
    #if DEBUG_ENABLE
    Serial.println("[EFFECTS] Changed to effect: " + String(effect));
    #endif
}

void EffectsEngine::setColor(uint8_t r, uint8_t g, uint8_t b) {
    solidColor = LEDController::RGB(r, g, b);
}

void EffectsEngine::setSpeed(uint8_t s) {
    speed = constrain(s, 0, 255);
}

void EffectsEngine::setBrightness(uint8_t bright) {
    brightness = constrain(bright, 0, 255);
    ledController.setBrightness(bright);
}

void EffectsEngine::updateRainbow() {
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        uint8_t hue = (rainbowHue + (i * 256 / NUM_LEDS)) % 256;
        uint8_t r, g, b;
        
        // HSV to RGB conversion (simplified)
        if (hue < 85) {
            r = 255; g = (hue * 3); b = 0;
        } else if (hue < 170) {
            r = (255 - (hue - 85) * 3); g = 255; b = 0;
        } else {
            r = 0; g = (255 - (hue - 170) * 3); b = (hue - 170) * 3;
        }
        
        ledController.setColorWithGamma(i, r, g, b);
    }
    
    rainbowHue = (rainbowHue + EFFECT_RAINBOW_SPEED) % 256;
    ledController.show();
}

void EffectsEngine::updateFire() {
    // Simplified fire effect using random values
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        if (random(256) < EFFECT_FIRE_SPARKING) {
            fireValues[i] = 255;
        } else {
            fireValues[i] = max(0, fireValues[i] - EFFECT_FIRE_COOLING);
        }
        
        // Map fire values to colors (orange/red)
        uint8_t r = fireValues[i];
        uint8_t g = (fireValues[i] * 3) / 4;
        uint8_t b = 0;
        
        ledController.setColorWithGamma(i, r, g, b);
    }
    
    ledController.show();
}

void EffectsEngine::updateConfetti() {
    // Random colors at random positions
    if (random(256) < EFFECT_CONFETTI_PROB) {
        uint16_t pos = random(NUM_LEDS);
        uint8_t r = random(256);
        uint8_t g = random(256);
        uint8_t b = random(256);
        ledController.setColorWithGamma(pos, r, g, b);
    }
    
    // Fade all LEDs
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        LEDController::RGB color = ledController.getColor(i);
        color.r = max(0, (int)color.r - 5);
        color.g = max(0, (int)color.g - 5);
        color.b = max(0, (int)color.b - 5);
        ledController.setColor(i, color);
    }
    
    ledController.show();
}

void EffectsEngine::updateStrobe() {
    static bool strobeState = false;
    strobeState = !strobeState;
    
    if (strobeState) {
        ledController.fill(solidColor);
    } else {
        ledController.clear();
    }
    
    ledController.show();
}

void EffectsEngine::updateChase() {
    static uint8_t pos = 0;
    
    ledController.clear();
    ledController.setColor(pos, solidColor);
    ledController.setColor((pos + 1) % NUM_LEDS, solidColor);
    ledController.show();
    
    pos = (pos + 1) % NUM_LEDS;
}

void EffectsEngine::updateTwinkle() {
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        if (random(256) < EFFECT_TWINKLE_SPEED) {
            ledController.setColor(i, solidColor);
        } else {
            ledController.setColor(i, LEDController::RGB(0, 0, 0));
        }
    }
    
    ledController.show();
}

void EffectsEngine::updateFade() {
    static uint8_t fadeValue = 0;
    static int8_t fadeDirection = 5;
    
    fadeValue += fadeDirection;
    if (fadeValue >= 255 || fadeValue <= 0) {
        fadeDirection = -fadeDirection;
    }
    
    LEDController::RGB fadedColor(
        (solidColor.r * fadeValue) / 255,
        (solidColor.g * fadeValue) / 255,
        (solidColor.b * fadeValue) / 255
    );
    
    ledController.fill(fadedColor);
    ledController.show();
}

void EffectsEngine::updateSparkle() {
    if (random(256) < 50) {
        uint16_t pos = random(NUM_LEDS);
        ledController.setColor(pos, LEDController::RGB(255, 255, 255));
    }
    
    // Fade all
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        LEDController::RGB color = ledController.getColor(i);
        color.r = max(0, (int)color.r - 20);
        color.g = max(0, (int)color.g - 20);
        color.b = max(0, (int)color.b - 20);
        ledController.setColor(i, color);
    }
    
    ledController.show();
}

void EffectsEngine::updateBreathing() {
    static uint8_t breathValue = 128;
    static int8_t breathDirection = 2;
    
    breathValue += breathDirection;
    if (breathValue >= 255 || breathValue <= 0) {
        breathDirection = -breathDirection;
    }
    
    LEDController::RGB breathingColor(
        (solidColor.r * breathValue) / 255,
        (solidColor.g * breathValue) / 255,
        (solidColor.b * breathValue) / 255
    );
    
    ledController.fill(breathingColor);
    ledController.show();
}

void EffectsEngine::updateSolid() {
    ledController.fill(solidColor);
    ledController.show();
}
