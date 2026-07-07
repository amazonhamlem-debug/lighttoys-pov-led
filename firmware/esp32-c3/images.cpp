/*
 * Image Manager Implementation
 */

#include "images.h"

ImageManager imageManager;

void ImageManager::begin() {
    // Initialize SPIFFS if enabled
    #if USE_SPIFFS
    if (!SPIFFS.begin(true)) {
        #if DEBUG_ENABLE
        Serial.println("[IMAGES] Failed to mount SPIFFS");
        #endif
    } else {
        #if DEBUG_ENABLE
        Serial.println("[IMAGES] SPIFFS mounted successfully");
        #endif
    }
    #endif
}

void ImageManager::end() {
    if (imageBuffer) {
        free(imageBuffer);
        imageBuffer = nullptr;
    }
}

bool ImageManager::loadImage(uint8_t imageIndex) {
    if (imageIndex >= MAX_IMAGES) {
        return false;
    }

    #if USE_SPIFFS
    String filename = "/image_" + String(imageIndex) + ".pov";
    
    File file = SPIFFS.open(filename, "r");
    if (!file) {
        #if DEBUG_ENABLE
        Serial.println("[IMAGES] File not found: " + filename);
        #endif
        return false;
    }
    
    uint16_t fileSize = file.size();
    
    // Free previous buffer
    if (imageBuffer) {
        free(imageBuffer);
    }
    
    // Allocate new buffer
    imageBuffer = (uint8_t*)malloc(fileSize);
    if (!imageBuffer) {
        file.close();
        return false;
    }
    
    // Read file
    file.read(imageBuffer, fileSize);
    file.close();
    
    currentHeader = (ImageHeader*)imageBuffer;
    currentImageSize = fileSize;
    currentImageIndex = imageIndex;
    
    #if DEBUG_ENABLE
    Serial.println("[IMAGES] Loaded image " + String(imageIndex) + 
                   ", size: " + String(fileSize) + " bytes");
    #endif
    
    return true;
    #else
    return false;
    #endif
}

bool ImageManager::saveImage(uint8_t imageIndex, const uint8_t* data, uint16_t size) {
    if (imageIndex >= MAX_IMAGES || !data || size == 0) {
        return false;
    }

    #if USE_SPIFFS
    String filename = "/image_" + String(imageIndex) + ".pov";
    
    File file = SPIFFS.open(filename, "w");
    if (!file) {
        return false;
    }
    
    file.write(data, size);
    file.close();
    
    #if DEBUG_ENABLE
    Serial.println("[IMAGES] Saved image " + String(imageIndex) + ", size: " + String(size));
    #endif
    
    return true;
    #else
    return false;
    #endif
}

uint16_t ImageManager::getImageSize(uint8_t imageIndex) {
    #if USE_SPIFFS
    String filename = "/image_" + String(imageIndex) + ".pov";
    File file = SPIFFS.open(filename, "r");
    if (!file) return 0;
    
    uint16_t size = file.size();
    file.close();
    return size;
    #else
    return 0;
    #endif
}

bool ImageManager::imageExists(uint8_t imageIndex) {
    #if USE_SPIFFS
    String filename = "/image_" + String(imageIndex) + ".pov";
    return SPIFFS.exists(filename);
    #else
    return false;
    #endif
}
