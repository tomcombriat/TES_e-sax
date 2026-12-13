#ifndef _CONFIG_
#define _CONFIG_


#define VERSION_NUMBER "2.0"

#define SN 2
//#define FIRST_FLASH // to initialize the eeprom
//#define NOTE_CONFIG DEC

#if (SN == 2)
#define BOARD_VERSION 42
#define NOTE_MAPPING "note_map_2.h"
#define N_MODIFIERS 6
#endif


#if (BOARD_VERSION == 42)
// SPI 0
#define SPI_CLK 2
#define SPI_TX 3
#define SPI_RX 4

// SPI 1
#define SPI1_CLK 10
#define SPI1_TX NOPIN
#define SPI1_RX 12



// Screen
#define OLED_SPI SPI
#define OLED_DC 6
#define OLED_CS 5
#define OLED_RESET 7

// Joystick
#define JOYX_PIN 27
#define JOYX_INVERTED true
#define JOYY_INVERTED false
#define JOYY_PIN 28
#define JOY_BUTTON_PIN 22
#define JOY_RESPONSE_TIME 10
#define JOYSTICK_SAFETY 30
#define JOYSTICK_DEAD_ZONE 50

// Battery
#define BATT_PIN 29

// Breath
#define BREATH_PIN 26


// Shift registers
#define N_SHIFT_REG 3
#define SR_LOAD_PIN 11
#define SR_SPI SPI1

// EEPROM
#define EEPROM_SCL 15
#define EEPROM_SDA 14

// NeoPixel
#define LED_DATA_PIN 21
#define NUM_LEDS 20



#endif



#endif
