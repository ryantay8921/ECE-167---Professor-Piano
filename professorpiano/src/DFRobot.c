#include "DFRobot.h"
#include <string.h>

/**
 * @brief Send a command to the LCD
 * @param cmd Command byte
 */
void LCD_Command(uint8_t cmd) {
    uint8_t data[2] = {0x80, cmd}; // Control byte + command
    I2C_WriteReg_2(LCD_ADDRESS, data[0], data[1]);
}

/**
 * @brief Send a character (data) to the LCD
 * @param data Character byte
 */
void LCD_Write(uint8_t data) {
    uint8_t payload[2] = {0x40, data}; // Control byte + data
    I2C_WriteReg_2(LCD_ADDRESS, payload[0], payload[1]);
}

/**
 * @brief Initialize the LCD
 */
void LCD_Init(void) {
    HAL_Delay(50);
    LCD_Command(LCD_FUNCTIONSET | 0x08);  // Set 2-line mode
    LCD_Command(LCD_DISPLAYCONTROL | LCD_DISPLAYON);
    LCD_Command(LCD_ENTRYMODESET | LCD_ENTRYLEFT);
    LCD_Clear();
}

/**
 * @brief Clear the LCD display
 */
void LCD_Clear(void) {
    LCD_Command(LCD_CLEARDISPLAY);
    HAL_Delay(2);
}

/**
 * @brief Set the cursor position on the LCD
 * @param col Column position (0-15)
 * @param row Row position (0-1)
 */
void LCD_SetCursor(uint8_t col, uint8_t row) {
    uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    LCD_Command(LCD_SETDDRAMADDR | (col + row_offsets[row]));
}

/**
 * @brief Print a string on the LCD
 * @param str String to be printed
 */
void LCD_Print(const char *str) {
    while (*str) {
        LCD_Write(*str++);
    }
}

/**
 * @brief Set the LCD backlight color
 * @param r Red component (0-255)
 * @param g Green component (0-255)
 * @param b Blue component (0-255)
 */
void LCD_SetBacklight(uint8_t r, uint8_t g, uint8_t b) {
    I2C_WriteReg_2(RGB_ADDRESS, REG_RED, r);
    I2C_WriteReg_2(RGB_ADDRESS, REG_GREEN, g);
    I2C_WriteReg_2(RGB_ADDRESS, REG_BLUE, b);
}
