/*
 * Image Management Module
 * Handles loading and managing POV images
 */

#ifndef IMAGES_H
#define IMAGES_H

#include <Arduino.h>
#include "config.h"

struct ImageHeader {
    uint32_t signature;      // "POV"
    uint8_t version;
    uint16_t numLeds;
    uint16_t numFrames;
    uint8_t speed;
    uint8_t padding[7];
};

class ImageManager {
public:
    void begin();
    void end();

    // Image operations
    bool loadImage(uint8_t imageIndex);
    bool saveImage(uint8_t imageIndex, const uint8_t* data, uint16_t size);
    uint8_t* getCurrentImageData() const { return imageBuffer; }
    ImageHeader* getCurrentImageHeader() const { return currentHeader; }

    // Image info
    uint16_t getNumFrames() const { return currentHeader ? currentHeader->numFrames : 0; }
    uint16_t getImageSize(uint8_t imageIndex);
    bool imageExists(uint8_t imageIndex);

private:
    uint8_t* imageBuffer = nullptr;
    ImageHeader* currentHeader = nullptr;
    uint16_t currentImageSize = 0;
    uint8_t currentImageIndex = 0xFF;
};

extern ImageManager imageManager;

#endif // IMAGES_H
