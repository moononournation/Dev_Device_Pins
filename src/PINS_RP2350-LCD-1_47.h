#pragma once

#define DEV_DEVICE_PINS

// SD card
#define SD_SUPPORTED
#define SD_SCK 10
#define SD_MOSI 11 // CMD
#define SD_MISO 12 // D0
#define SD_D1 13
#define SD_D2 14
#define SD_CS 15 // D3

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
#define GFX_BL 21
Arduino_DataBus *bus = new Arduino_RPiPicoSPI(16 /* DC */, 17 /* CS */, 18 /* SCK */, 19 /* MOSI */, GFX_NOT_DEFINED /* MISO */, spi0 /* spi */);
Arduino_GFX *gfx = new Arduino_ST7789(
    bus, 20 /* RST */, 0 /* rotation */, true /* IPS */, 172 /* width */, 320 /* height */,
    34 /* col offset 1 */, 0 /* row offset 1 */, 34 /* col offset 2 */, 0 /* row offset 2 */);
#define GFX_SPEED 80000000UL

// NeoPixel
#define NEOPIXEL_SUPPORTED
#define NEOPIXEL_PIN 22
#define NEOPIXEL_DEFAULT_BRIGHTNESS 4 // 1-255
#define NEOPIXEL_WIDTH 1
#define NEOPIXEL_HEIGHT 1
