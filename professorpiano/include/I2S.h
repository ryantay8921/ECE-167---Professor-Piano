/**
 * @file    sine_wave.h
 * 
 * 
 * 
 *
 * @author  Ryan Taylor
 *
 * @date    28 Feb 2025
 * 
 **/

#ifndef I2S_H
#define I2S_H

#include "stm32f4xx_hal.h"

// External declaration for I2S handle.
extern I2S_HandleTypeDef hi2s1;

// Function prototypes.
void I2S_Init(void);
void HAL_I2S_MspInit(I2S_HandleTypeDef *hi2s);

/** Error_Handler()
 * 
 * Enter a state of blinking the status LED on-board the Nucleo, indefinitely.
 */
void Error_Handler_2(void);

#endif // I2S_H
