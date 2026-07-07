/*
 * POV (Persistence of Vision) Rendering Engine
 * Handles frame-by-frame rendering synchronized with rotation
 */

#ifndef POV_ENGINE_H
#define POV_ENGINE_H

#include <Arduino.h>
#include "config.h"
#include "leds.h"

class POVEngine {
public:
    enum SyncMode {
        SYNC_TIMING = 0,    // Use stable timer
        SYNC_HALL_SENSOR = 1 // Use Hall sensor pulses
    };

    // Initialization
    void begin(SyncMode mode = SYNC_TIMING);
    void end();

    // Frame management
    void setFrameData(const uint8_t* frameData, uint16_t frameSize);
    void setCurrentFrame(uint16_t frame);
    uint16_t getCurrentFrame() const { return currentFrame; }

    // Rendering
    void update();  // Call frequently (non-blocking)
    void render();  // Render current frame to LEDs

    // Control
    void start();
    void stop();
    void setPaused(bool pause);
    void setSpeed(uint8_t speed);  // 0-255
    void setRotationRPM(float rpm);

    // Status
    bool isRunning() const { return running; }
    bool isPaused() const { return paused; }
    float getCurrentRPM() const { return currentRPM; }
    float getFrameRate() const { return frameRate; }

private:
    // State
    bool running = false;
    bool paused = false;
    SyncMode syncMode = SYNC_TIMING;

    // Frame management
    uint16_t currentFrame = 0;
    uint16_t totalFrames = FRAMES_PER_REVOLUTION;
    uint8_t* frameBuffer = nullptr;
    uint16_t frameBufferSize = 0;

    // Timing
    unsigned long lastUpdateTime = 0;
    unsigned long lastFrameTime = 0;
    float frameRate = 0.0f;
    float currentRPM = 0.0f;
    uint8_t speedMultiplier = 100;  // 0-255, default 100%

    // Hall sensor
    volatile uint16_t hallPulseCount = 0;
    unsigned long lastHallPulseTime = 0;

    // Rotation calculation
    void updateRotation();
    void updateFrameByTiming();
    void updateFrameByHallSensor();

    // Frame rendering
    void renderFrame(uint16_t frameIdx);
};

extern POVEngine povEngine;

#endif // POV_ENGINE_H
