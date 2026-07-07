/*
 * Configuration file for Lighttoys POV LED System
 * ESP32-C3 / ESP8266 Compatible
 */

#ifndef CONFIG_H
#define CONFIG_H

// ==================== HARDWARE PINS ====================
#define LED_PIN              8      // GPIO8 - Data pin for WS2812B
#define BUTTON_PIN           3      // GPIO3 - Button for control
#define SENSOR_HALL_PIN      4      // GPIO4 - Hall sensor (optional)
#define POWER_SENSE_PIN      5      // GPIO5 - Battery voltage sense

// ==================== LED CONFIGURATION ====================
#define NUM_LEDS             144    // Number of LEDs in strip
#define LED_TYPE             WS2812B
#define COLOR_ORDER          GRB    // Green, Red, Blue
#define BRIGHTNESS_CORRECTION 255   // 0-255, corrects color bias

// ==================== POV ENGINE SETTINGS ====================
#define FRAMES_PER_REVOLUTION 240   // 240 frames = 1.5° per frame
#define UPDATE_FREQUENCY      120   // Hz - frequency of LED updates
#define USE_HALL_SENSOR       0     // 0=timing based, 1=Hall sensor sync
#define TIMER_RESOLUTION      1000  // microseconds

// ==================== IMAGE & ANIMATION SETTINGS ====================
#define MAX_IMAGES           10     // Maximum number of stored images
#define MAX_IMAGE_SIZE       1024   // Max bytes per image in SPIFFS
#define IMAGE_DEFAULT_SPEED  100    // Default animation speed (0-255)
#define IMAGE_DEFAULT_BRIGHT 200    // Default brightness (0-255)

// ==================== MEMORY & STORAGE ====================
#define USE_SPIFFS           1      // Use SPIFFS for image storage
#define SPIFFS_SIZE          2097152 // 2MB for SPIFFS
#define EEPROM_SIZE          512    // EEPROM size for settings
#define EEPROM_ADDR_CONFIG   0     // Address for configuration

// ==================== BUTTON SETTINGS ====================
#define BUTTON_DEBOUNCE_MS   50     // Debounce time in ms
#define BUTTON_LONG_PRESS_MS 1000   // Long press detection time
#define BUTTON_DOUBLE_TAP_MS 300    // Double tap detection time

// ==================== EFFECT SETTINGS ====================
#define EFFECT_RAINBOW_SPEED 20     // Speed of rainbow effect
#define EFFECT_FIRE_COOLING  55     // Cooling factor for fire effect
#define EFFECT_FIRE_SPARKING 120    // Sparking factor for fire effect
#define EFFECT_CONFETTI_PROB 50     // Probability of confetti (0-255)
#define EFFECT_TWINKLE_SPEED 10     // Speed of twinkle effect

// ==================== SERIAL COMMUNICATION ====================
#define SERIAL_BAUD          115200 // Serial monitor baud rate
#define DEBUG_ENABLE         1      // Enable debug messages

// ==================== GAMMA CORRECTION ====================
// Pre-computed gamma correction table for better color accuracy
const uint8_t PROGMEM gamma8[] = {
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
    0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  1,  1,  1,
    1,  1,  1,  1,  1,  1,  1,  1,  1,  2,  2,  2,  2,  2,  2,  2,
    2,  2,  3,  3,  3,  3,  3,  3,  3,  4,  4,  4,  4,  4,  5,  5,
    5,  5,  6,  6,  6,  6,  7,  7,  7,  7,  8,  8,  8,  9,  9,  9,
    10, 10, 10, 11, 11, 11, 12, 12, 13, 13, 13, 14, 14, 15, 15, 16,
    16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24,
    25, 25, 26, 27, 27, 28, 29, 29, 30, 31, 32, 32, 33, 34, 35, 35,
    36, 37, 38, 39, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
    50, 51, 52, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 66, 67,
    68, 69, 70, 72, 73, 74, 75, 77, 78, 79, 81, 82, 83, 85, 86, 87,
    89, 90, 92, 93, 95, 96, 98, 99, 101, 102, 104, 105, 107, 109, 110, 112,
    113, 115, 117, 118, 120, 121, 123, 125, 126, 128, 130, 132, 133, 135, 137, 139,
    140, 142, 144, 146, 148, 150, 151, 153, 155, 157, 159, 161, 163, 165, 167, 169,
    171, 173, 175, 177, 179, 181, 183, 185, 187, 189, 191, 193, 196, 198, 200, 202,
    204, 206, 209, 211, 213, 215, 218, 220, 222, 224, 227, 229, 231, 234, 236, 239
};

// ==================== DEVICE PROFILES ====================
#define DEVICE_TYPE 1  // 1=Staff, 2=Leviwand, 3=Poi

const char DEVICE_NAMES[][20] = {
    "Staff",
    "Leviwand",
    "Poi"
};

#endif // CONFIG_H
