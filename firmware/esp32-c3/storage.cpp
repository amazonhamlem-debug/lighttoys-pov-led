/*
 * Storage Manager Implementation
 */

#include "storage.h"
#include <EEPROM.h>

StorageManager storageManager;

void StorageManager::begin() {
    EEPROM.begin(EEPROM_SIZE);
    loadConfig();
    
    #if DEBUG_ENABLE
    Serial.println("[STORAGE] EEPROM initialized, size: " + String(EEPROM_SIZE));
    #endif
}

void StorageManager::end() {
    EEPROM.end();
}

void StorageManager::loadConfig() {
    EEPROM.get(EEPROM_ADDR_CONFIG, config);
    
    // Validate magic number
    if (config.magic != 0x504F5601) {
        resetConfig();
    }
    
    #if DEBUG_ENABLE
    Serial.println("[STORAGE] Config loaded - Image: " + String(config.currentImage) + 
                   ", Brightness: " + String(config.brightness));
    #endif
}

void StorageManager::saveConfig() {
    EEPROM.put(EEPROM_ADDR_CONFIG, config);
    EEPROM.commit();
    
    #if DEBUG_ENABLE
    Serial.println("[STORAGE] Config saved");
    #endif
}

void StorageManager::resetConfig() {
    config = DeviceConfig();
    saveConfig();
    
    #if DEBUG_ENABLE
    Serial.println("[STORAGE] Config reset to defaults");
    #endif
}
