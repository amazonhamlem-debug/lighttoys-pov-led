/*
 * POV Engine Implementation
 */

#include "pov_engine.h"
#include "leds.h"

POVEngine povEngine;

void POVEngine::begin(SyncMode mode) {
    syncMode = mode;
    lastUpdateTime = micros();
    
    if (syncMode == SYNC_HALL_SENSOR) {
        pinMode(SENSOR_HALL_PIN, INPUT);
        // TODO: Configure interrupt for Hall sensor
    }
    
    #if DEBUG_ENABLE
    Serial.println("[POV] Engine initialized with mode: " + String(mode));
    #endif
}

void POVEngine::end() {
    stop();
    if (frameBuffer) {
        free(frameBuffer);
        frameBuffer = nullptr;
    }
}

void POVEngine::setFrameData(const uint8_t* frameData, uint16_t frameSize) {
    // Allocate buffer for frame data
    if (frameBuffer) {
        free(frameBuffer);
    }
    
    frameBuffer = (uint8_t*)malloc(frameSize);
    if (frameBuffer) {
        memcpy(frameBuffer, frameData, frameSize);
        frameBufferSize = frameSize;
        totalFrames = FRAMES_PER_REVOLUTION;
    }
}

void POVEngine::setCurrentFrame(uint16_t frame) {
    currentFrame = frame % totalFrames;
}

void POVEngine::update() {
    if (!running || paused) return;
    
    unsigned long currentTime = micros();
    unsigned long deltaTime = currentTime - lastUpdateTime;
    lastUpdateTime = currentTime;

    // Update frame based on sync mode
    if (syncMode == SYNC_TIMING) {
        updateFrameByTiming();
    } else if (syncMode == SYNC_HALL_SENSOR) {
        updateFrameByHallSensor();
    }
    
    // Render current frame
    renderFrame(currentFrame);
}

void POVEngine::updateFrameByTiming() {
    unsigned long currentTime = micros();
    unsigned long frameIntervalUs = (1000000UL / UPDATE_FREQUENCY) * (100 / speedMultiplier);
    
    if (currentTime - lastFrameTime >= frameIntervalUs) {
        lastFrameTime = currentTime;
        currentFrame = (currentFrame + 1) % totalFrames;
    }
}

void POVEngine::updateFrameByHallSensor() {
    // TODO: Implement Hall sensor-based frame advancement
}

void POVEngine::renderFrame(uint16_t frameIdx) {
    if (!frameBuffer || frameBufferSize == 0) {
        return;
    }
    
    // Calculate offset for this frame
    uint16_t bytesPerFrame = NUM_LEDS * 3;  // RGB = 3 bytes per LED
    uint16_t offset = (frameIdx % totalFrames) * bytesPerFrame;
    
    if (offset + bytesPerFrame > frameBufferSize) {
        return;  // Frame data out of bounds
    }
    
    // Copy frame data to LEDs with gamma correction
    for (uint16_t i = 0; i < NUM_LEDS; i++) {
        uint16_t idx = offset + (i * 3);
        uint8_t r = frameBuffer[idx];
        uint8_t g = frameBuffer[idx + 1];
        uint8_t b = frameBuffer[idx + 2];
        
        ledController.setColorWithGamma(i, r, g, b);
    }
    
    ledController.show();
}

void POVEngine::start() {
    running = true;
    paused = false;
    lastUpdateTime = micros();
    lastFrameTime = micros();
    
    #if DEBUG_ENABLE
    Serial.println("[POV] Engine started");
    #endif
}

void POVEngine::stop() {
    running = false;
    ledController.clear();
    ledController.show();
    
    #if DEBUG_ENABLE
    Serial.println("[POV] Engine stopped");
    #endif
}

void POVEngine::setPaused(bool pause) {
    paused = pause;
}

void POVEngine::setSpeed(uint8_t speed) {
    speedMultiplier = constrain(speed, 0, 255);
}

void POVEngine::setRotationRPM(float rpm) {
    currentRPM = rpm;
    // Calculate frame rate from RPM
    frameRate = (rpm * FRAMES_PER_REVOLUTION) / 60.0f;
}

void POVEngine::updateRotation() {
    // TODO: Calculate actual rotation rate from Hall sensor or timing
}
