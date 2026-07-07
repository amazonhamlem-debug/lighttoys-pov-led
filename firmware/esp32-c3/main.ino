/*
 * Main sketch for Lighttoys POV LED System
 * ESP32-C3 / ESP8266 Compatible
 */

#include "config.h"
#include "leds.h"
#include "pov_engine.h"
#include "effects.h"
#include "buttons.h"
#include "storage.h"
#include "images.h"

// ==================== GLOBAL STATE ====================
uint8_t currentMode = 0;  // 0=POV Images, 1=Effects
uint8_t currentImage = 0;
uint8_t currentEffect = 0;
bool povRunning = false;

// ==================== FUNCTION PROTOTYPES ====================
void initializeSystem();
void handleButtonInput();
void updateDisplay();
void loadNextImage();
void loadPreviousImage();
void cycleEffect();

// ==================== SETUP ====================
void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(500);  // Wait for serial to stabilize
    
    #if DEBUG_ENABLE
    Serial.println("\n\n=== Lighttoys POV LED System ===");
    Serial.println("Version 1.0");
    Serial.println("Device: " + String(DEVICE_NAMES[DEVICE_TYPE - 1]));
    #endif
    
    initializeSystem();
    
    #if DEBUG_ENABLE
    Serial.println("System initialized successfully!");
    #endif
}

// ==================== MAIN LOOP ====================
void loop() {
    // Non-blocking updates
    buttonController.update();
    handleButtonInput();
    
    if (currentMode == 0) {
        // POV mode
        povEngine.update();
    } else {
        // Effects mode
        effectsEngine.update();
    }
    
    // Small delay to prevent overwhelming the ESP
    delayMicroseconds(100);
}

// ==================== IMPLEMENTATION ====================
void initializeSystem() {
    // Initialize storage first (loads saved config)
    storageManager.begin();
    
    // Initialize LED controller
    ledController.begin();
    ledController.clear();
    ledController.show();
    
    // Initialize POV engine
    povEngine.begin(USE_HALL_SENSOR ? POVEngine::SYNC_HALL_SENSOR : POVEngine::SYNC_TIMING);
    
    // Initialize effects engine
    effectsEngine.begin();
    
    // Initialize button controller
    buttonController.begin();
    
    // Initialize image manager
    imageManager.begin();
    
    // Load last configuration
    currentImage = storageManager.getConfig().currentImage;
    currentEffect = storageManager.getConfig().effectType;
    uint8_t brightness = storageManager.getConfig().brightness;
    uint8_t speed = storageManager.getConfig().speed;
    
    ledController.setBrightness(brightness);
    povEngine.setSpeed(speed);
    effectsEngine.setSpeed(speed);
    
    // Show startup animation
    for (uint8_t i = 0; i < 3; i++) {
        ledController.fill(LEDController::RGB(0, 255, 0));
        ledController.show();
        delay(100);
        ledController.clear();
        ledController.show();
        delay(100);
    }
    
    // Try to load first image
    if (imageManager.loadImage(currentImage)) {
        currentMode = 0;  // POV mode
        povEngine.start();
    } else {
        // Fallback to effects mode
        currentMode = 1;  // Effects mode
        effectsEngine.setEffect((EffectsEngine::EffectType)currentEffect);
    }
}

void handleButtonInput() {
    ButtonController::ButtonEvent event = buttonController.getEvent();
    
    if (event == ButtonController::BUTTON_SHORT_PRESS) {
        if (currentMode == 0) {
            // In POV mode: cycle through images
            loadNextImage();
        } else {
            // In Effects mode: cycle through effects
            cycleEffect();
        }
        #if DEBUG_ENABLE
        Serial.println("[MAIN] Short press detected");
        #endif
    } 
    else if (event == ButtonController::BUTTON_LONG_PRESS) {
        // Toggle between POV and Effects mode
        currentMode = 1 - currentMode;
        
        if (currentMode == 0) {
            povEngine.start();
            effectsEngine.setBrightness(0);  // Hide effects
            #if DEBUG_ENABLE
            Serial.println("[MAIN] Switched to POV mode");
            #endif
        } else {
            povEngine.stop();
            effectsEngine.setEffect((EffectsEngine::EffectType)currentEffect);
            #if DEBUG_ENABLE
            Serial.println("[MAIN] Switched to Effects mode");
            #endif
        }
        
        // Save mode preference
        storageManager.getConfig().currentImage = currentImage;
        storageManager.saveConfig();
    }
}

void loadNextImage() {
    uint8_t nextImage = (currentImage + 1) % MAX_IMAGES;
    
    if (imageManager.loadImage(nextImage)) {
        currentImage = nextImage;
        
        // Get frame data from loaded image
        uint8_t* frameData = imageManager.getCurrentImageData();
        uint16_t frameSize = imageManager.getImageSize(currentImage);
        
        if (frameData && frameSize > 0) {
            povEngine.setFrameData(frameData, frameSize);
            storageManager.getConfig().currentImage = currentImage;
            storageManager.saveConfig();
            
            #if DEBUG_ENABLE
            Serial.println("[MAIN] Loaded image " + String(currentImage));
            #endif
        }
    } else {
        #if DEBUG_ENABLE
        Serial.println("[MAIN] Failed to load image " + String(nextImage));
        #endif
    }
}

void loadPreviousImage() {
    uint8_t prevImage = (currentImage - 1 + MAX_IMAGES) % MAX_IMAGES;
    
    if (imageManager.loadImage(prevImage)) {
        currentImage = prevImage;
        
        uint8_t* frameData = imageManager.getCurrentImageData();
        uint16_t frameSize = imageManager.getImageSize(currentImage);
        
        if (frameData && frameSize > 0) {
            povEngine.setFrameData(frameData, frameSize);
            storageManager.getConfig().currentImage = currentImage;
            storageManager.saveConfig();
            
            #if DEBUG_ENABLE
            Serial.println("[MAIN] Loaded image " + String(currentImage));
            #endif
        }
    }
}

void cycleEffect() {
    currentEffect = (currentEffect + 1) % 10;  // 10 effects
    effectsEngine.setEffect((EffectsEngine::EffectType)currentEffect);
    storageManager.getConfig().effectType = currentEffect;
    storageManager.saveConfig();
    
    #if DEBUG_ENABLE
    Serial.println("[MAIN] Effect changed to " + String(currentEffect));
    #endif
}
