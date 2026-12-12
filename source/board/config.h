#ifndef _BOARD_CONFIG_H_
#define _BOARD_CONFIG_H_

#include <driver/gpio.h>

// Custom board: ESP32-C3 + INMP441 (I2S mic) + MAX98357A (I2S amp) + ST7789 SPI LCD
// No eFuse burning. Only uses C3 safe GPIOs (0,1,3,4,5,6,7,10,11).
// Flash pins 12-17 and strapping 2/8 avoided. USB-JTAG 18/19 unused.

// Duplex mode: mic and speaker share BCLK/WS, needs equal sample rates.
// 48kHz so PCM5102 DAC gets BCK=48k*32=1.536MHz (>1MHz) to lock its PLL.
// Firmware resamples mic 48k -> 16k internally for WakeNet/VAD (no wake impact).
#define AUDIO_INPUT_SAMPLE_RATE  48000
#define AUDIO_OUTPUT_SAMPLE_RATE 48000

// Duplex I2S pins (shared clock)
#define AUDIO_I2S_GPIO_BCLK GPIO_NUM_4
#define AUDIO_I2S_GPIO_WS   GPIO_NUM_5
#define AUDIO_I2S_GPIO_DIN  GPIO_NUM_3   // INMP441 SD -> ESP32
#define AUDIO_I2S_GPIO_DOUT GPIO_NUM_1   // ESP32 -> MAX98357A DIN

#define BUILTIN_LED_GPIO        GPIO_NUM_NC
#define BOOT_BUTTON_GPIO        GPIO_NUM_9
#define TOUCH_BUTTON_GPIO       GPIO_NUM_NC
#define VOLUME_UP_BUTTON_GPIO   GPIO_NUM_NC
#define VOLUME_DOWN_BUTTON_GPIO GPIO_NUM_NC

// ST7789 SPI display.
// CS now software-controlled via GPIO0 (was NC/hardware-tied-low).
//   This fixes black-screen when CS was left floating.
// RST and BLK stay tied to 3.3V (NC in firmware) - always on.
#define DISPLAY_MOSI_PIN      GPIO_NUM_7
#define DISPLAY_CLK_PIN       GPIO_NUM_6
#define DISPLAY_DC_PIN        GPIO_NUM_10
#define DISPLAY_CS_PIN        GPIO_NUM_0
#define DISPLAY_RST_PIN       GPIO_NUM_NC
#define DISPLAY_BACKLIGHT_PIN GPIO_NUM_NC

// 1.54" ST7789, typical 240x240 (adjust if your panel differs)
#define LCD_TYPE_ST7789_SERIAL
#define DISPLAY_WIDTH   240
#define DISPLAY_HEIGHT  240
#define DISPLAY_MIRROR_X false
#define DISPLAY_MIRROR_Y false
#define DISPLAY_SWAP_XY  false
#define DISPLAY_INVERT_COLOR     true
#define DISPLAY_RGB_ORDER  LCD_RGB_ELEMENT_ORDER_RGB
#define DISPLAY_OFFSET_X  0
#define DISPLAY_OFFSET_Y  0
#define DISPLAY_BACKLIGHT_OUTPUT_INVERT false
#define DISPLAY_SPI_MODE  0

#endif // _BOARD_CONFIG_H_
