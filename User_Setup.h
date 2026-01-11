// TFT_eSPI User Setup for Bad Apple - ESP32 + ILI9341
// Place this file in your sketch folder

#define USER_SETUP_INFO "Bad Apple ESP32 ILI9341"

// ##################################################################################
// Driver Selection
// ##################################################################################
#define ILI9341_DRIVER

// ##################################################################################
// Pin Definitions for ESP32 NodeMCU-32S
// ##################################################################################
#define TFT_MISO -1 // Not used (set to -1 if not connected)
#define TFT_MOSI 23 // SDA/SDI/MOSI
#define TFT_SCLK 18 // SCL/SCK/CLK
#define TFT_CS 5    // Chip Select
#define TFT_DC 2    // Data/Command (RS)
#define TFT_RST 4   // Reset (or -1 if connected to ESP32 RST)

// ##################################################################################
// Fonts - Comment out to save flash if not needed
// ##################################################################################
#define LOAD_GLCD  // Original Adafruit 8 pixel font
#define LOAD_FONT2 // Small 16 pixel high font
#define LOAD_FONT4 // Medium 26 pixel high font
#define LOAD_FONT6 // Large 48 pixel high numbers
#define LOAD_FONT7 // 7 segment 48 pixel font
#define LOAD_FONT8 // Large 75 pixel font
#define LOAD_GFXFF // FreeFonts

#define SMOOTH_FONT

// ##################################################################################
// SPI Settings - 40MHz is reliable, 80MHz may work on some displays
// ##################################################################################
#define SPI_FREQUENCY 40000000 // 40 MHz
#define SPI_READ_FREQUENCY 20000000
#define SPI_TOUCH_FREQUENCY 2500000

// ##################################################################################
// Other Settings
// ##################################################################################
// Use the ESP32's VSPI port
// HSPI = 2, VSPI = 3
#define USE_HSPI_PORT

// For ESP32 DMA support
#define TFT_SPI_MODE SPI_MODE0
