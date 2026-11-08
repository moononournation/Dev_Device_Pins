#pragma once

// Check if selected right Board
#if !defined(ESP32) || !defined(CONFIG_IDF_TARGET_ESP32C6)
#error "Please select Board: ESP32C6"
#endif
// Check if enabled USB CDC On Boot
#if !ARDUINO_USB_CDC_ON_BOOT
#error "Please select USB CDC On Boot: Enabled"
#endif

#define DEV_DEVICE_PINS

// Dev Device init macro
#define DEV_DEVICE_INIT()      \
  {                            \
    pinMode(SD_CS, OUTPUT);    \
    digitalWrite(SD_CS, HIGH); \
  }

// Button
#define BTN_A 9

// SPI
#define SPI_SHARED
#define SPI_SCK 7
#define SPI_MOSI 6
#define SPI_MISO 5
#define SPI_SPEED 40000000UL

// SD card
#define SD_SUPPORTED
#define SD_CS 4

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
#define GFX_BL 22
Arduino_DataBus *bus = new Arduino_HWSPI(15 /* DC */, 14 /* CS */, SPI_SCK, SPI_MOSI, SPI_MISO);
Arduino_ST7789 *gfx = new Arduino_ST7789(bus, 21 /* RST */, 3 /* rotation */, true /* IPS */, 172 /* width */, 320 /* height */, 34 /* col offset 1 */, 0 /* row offset 1 */, 34 /* col offset 2 */, 0 /* row offset 2 */);
#define GFX_SPEED SPI_SPEED

// NeoPixel
#define NEOPIXEL_SUPPORTED
#define NEOPIXEL_PIN 8
#define NEOPIXEL_DEFAULT_BRIGHTNESS 4 // 1-255
#define NEOPIXEL_WIDTH 1
#define NEOPIXEL_HEIGHT 1

// I2S output
#define I2S_OUTPUT
#define I2S_DEFAULT_GAIN_LEVEL 2.0
#define I2S_OUTPUT_NUM I2S_NUM_0
#define I2S_MCLK -1
#define I2S_BCLK 2
#define I2S_LRCK 3
#define I2S_DOUT 1
#define I2S_DIN -1
