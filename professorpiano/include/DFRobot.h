#ifndef DFRobot_LCD_H
#define DFRobot_LCD_H

#include <stdint.h>
#include "I2C_2.h"  // Using your existing I2C driver

// I2C Addresses
#define LCD_ADDRESS  (0x7C >> 1)  // LCD Controller Address
#define RGB_ADDRESS  (0x2D)       // RGB Backlight Controller Address

// LCD Command Definitions
#define LCD_CLEARDISPLAY   0x01
#define LCD_RETURNHOME     0x02
#define LCD_ENTRYMODESET   0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_FUNCTIONSET    0x20
#define LCD_SETCGRAMADDR   0x40
#define LCD_SETDDRAMADDR   0x80

// Entry Mode Flags
#define LCD_ENTRYLEFT          0x02
#define LCD_ENTRYSHIFTDECREMENT 0x00

// Display Flags
#define LCD_DISPLAYON  0x04
#define LCD_CURSORON   0x02
#define LCD_BLINKON    0x01

// Color Register Definitions
#define REG_RED   0x04
#define REG_GREEN 0x03
#define REG_BLUE  0x02

// LCD Functions
void LCD_Init(void);
void LCD_Clear(void);
void LCD_Home(void);
void LCD_SetCursor(uint8_t col, uint8_t row);
void LCD_Print(const char *str);
void LCD_Command(uint8_t cmd);
void LCD_Write(uint8_t data);
void LCD_SetBacklight(uint8_t r, uint8_t g, uint8_t b);

#endif // DFRobot_LCD_H
