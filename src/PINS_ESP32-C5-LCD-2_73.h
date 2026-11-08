#pragma once

// Check if selected right Board
#if !defined(ESP32) || !CONFIG_IDF_TARGET_ESP32C5
#error "Please select Board: ESP32C5"
#endif

// Check if selected right PSRAM option
#if !defined(BOARD_HAS_PSRAM)
#error "Please select PSRAM: Enabled"
#endif

#define DEV_DEVICE_PINS

// I2C
#define I2C_SUPPORTED
#define I2C_SDA 27
#define I2C_SCL 26
#define I2C_FREQ 400000UL

#include <Wire.h>
static uint16_t io_ext_state = 0xFFFF;
static bool io_ext_write(uint8_t reg, const uint8_t *data, size_t len)
{
  Wire.beginTransmission(0x24 /* IO_EXT_ADDR */);
  Wire.write(reg);
  Wire.write(data, len);
  return Wire.endTransmission() == 0;
}
static bool io_ext_write_u16(uint8_t reg, uint16_t value)
{
  uint8_t data[2] = {static_cast<uint8_t>(value & 0xFF), static_cast<uint8_t>(value >> 8)};
  return io_ext_write(reg, data, sizeof(data));
}
static bool io_ext_init()
{
  if (!io_ext_write_u16(0x02 /* IO_EXT_MODE_REG */, 0xFFF7))
  {
    return false;
  }
  io_ext_state = 0xFFFF;
  return io_ext_write_u16(0x03 /* IO_EXT_OUT_REG */, io_ext_state);
}
static void io_ext_output(uint8_t pin, bool value)
{
  if (value)
  {
    io_ext_state |= (1U << pin);
  }
  else
  {
    io_ext_state &= ~(1U << pin);
  }
  io_ext_write_u16(0x03 /* IO_EXT_OUT_REG */, io_ext_state);
}

// Dev Device init macro
#define DEV_DEVICE_INIT()                         \
  {                                               \
    Wire.begin(I2C_SDA, I2C_SCL);                 \
    io_ext_init();                                \
    io_ext_output(0 /* IO_EXT_LCD_RST */, false); \
    delay(20);                                    \
    io_ext_output(0 /* IO_EXT_LCD_RST */, true);  \
    delay(150);                                   \
  }

// Button
#define BTN_A 28
#define BTN_LEFT 2
#define BTN_RIGHT 3

// SPI
#define SPI_SHARED
#define SPI_SCK 6
#define SPI_MOSI 7
#define SPI_MISO 5
#define SPI_SPEED 40000000UL

// SD card
#define SD_SUPPORTED
#define SD_CS 9 // D3

// Display
#define GFX_SUPPORTED
#include <Arduino_GFX_Library.h>
Arduino_DataBus *bus = new Arduino_HWSPI(4 /* DC */, 8 /* CS */, SPI_SCK, SPI_MOSI, SPI_MISO);
Arduino_GFX *gfx = new Arduino_ILI9488_18bit(
    bus, GFX_NOT_DEFINED /* RST */, 0 /* rotation */, true /* IPS */, 320 /* width */, 320 /* height */,
    0 /* col offset 1 */, 0 /* row offset 1 */, 0 /* col offset 2 */, 160 /* row offset 2 */);
#define GFX_SPEED SPI_SPEED

// RTC
#define RTC_SUPPORT
#include <PCF85063A.h>
#define RTC_CLASS PCF85063A
