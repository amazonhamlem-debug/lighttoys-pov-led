/*
 * Storage Module (EEPROM / Preferences)
 * Handles persistent configuration storage
 */

#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>
#include "config.h"

struct DeviceConfig {
    uint32_t magic = 0x504F5601;  // "POV" + version
    uint8_t currentImage = 0;
    uint8_t brightness = 200;
    uint8_t speed = 100;
    uint8_t effectType = 0;
    uint8_t reserved[12];
};

class StorageManager {
public:
    void begin();
    void end();

    // Configuration management
    void loadConfig();
    void saveConfig();
    void resetConfig();

    // Direct access to config
    DeviceConfig& getConfig() { return config; }
    void setConfig(const DeviceConfig& cfg) { config = cfg; }

private:
    DeviceConfig config;
};

extern StorageManager storageManager;

#endif // STORAGE_H
