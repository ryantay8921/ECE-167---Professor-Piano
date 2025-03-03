/**
 * @file    I2C.c
 * @author  Adam Korycki
 *
 * @date    3 Oct 2023
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <stdint.h>
 #include "stm32f4xx_hal.h"
 #include "stm32f4xx_hal_i2c.h"
 #include "I2C1.h"
 #include "I2C2.h"
 
 /*  MODULE-LEVEL DEFINITIONS, MACROS    */
 // Boolean defines for TRUE, FALSE, SUCCESS and ERROR.
 #ifndef FALSE
 #define FALSE ((int8_t) 0)
 #endif  /*  FALSE   */
 #ifndef TRUE
 #define TRUE ((int8_t) 1)
 #endif  /*  TRUE    */
 #ifndef ERROR
 #define ERROR ((int8_t) -1)
 #endif  /*  ERROR   */
 #ifndef SUCCESS
 #define SUCCESS ((int8_t) 1)
 #endif  /*  SUCCESS */
 
 I2C_HandleTypeDef hi2c1;
 
 static uint8_t initStatus = FALSE;
 
 
 /*  FUNCTIONS   */
 /** I2C_Init()
  *
  * Initializes the I2C System at standard speed (100Kbps).
  *
  * @return SUCCESS or ERROR
  */
 int8_t I2C1_Init(void)
 {
     // Enable the clocks for GPIOB and I2C1
     __HAL_RCC_GPIOB_CLK_ENABLE();
     __HAL_RCC_I2C1_CLK_ENABLE();
     
     // Configure PB8 (I2C1_SCL) and PB9 (I2C1_SDA) as open-drain, pull-up, alt function 4
     GPIO_InitTypeDef GPIO_InitStruct = {0};
     GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
     GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
     GPIO_InitStruct.Pull = GPIO_PULLUP;
     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
     GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
     HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 
     // Now do the I2C1 peripheral init
     if (initStatus == FALSE)
     {
         hi2c1.Instance = I2C1;
         hi2c1.Init.ClockSpeed = 100000;
         hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
         hi2c1.Init.OwnAddress1 = 0;
         hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
         hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
         hi2c1.Init.OwnAddress2 = 0;
         hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
         hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
 
         if (HAL_I2C_Init(&hi2c1) != HAL_OK)
         {
             // If init fails, return ERROR
             return ERROR;
         }
         initStatus = TRUE;
     }
     return SUCCESS;
 }
 
 /** I2C_ReadRegister(I2CAddress, deviceRegisterAddress)
  *
  * Reads one device register on chosen I2C device.
  *
  * @param   I2CAddresss             (unsigned char) 7-bit address of I2C device
  *                                                  wished to interact with.
  * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
  *                                                  device.
  * @return                          (unsigned char) Value at register or 0.
  */
 unsigned char I2C1_ReadRegister(
     unsigned char I2C1Address,
     unsigned char deviceRegisterAddress
 )
 {
     HAL_StatusTypeDef ret;
     I2C1Address = I2C1Address << 1; // use 8-bit address
     uint8_t* data = &deviceRegisterAddress;
 
     // Start condition; wait for it to end, this is internal and cannot stall.
     ret = HAL_I2C_Master_Transmit(&hi2c1, I2C1Address, data, 1, HAL_MAX_DELAY);
     if (ret != HAL_OK)
     {
         printf("I2C Tx Error on read start condition\r\n");
         return 0;
     }
 
     // Get byte; wait for it to end, this is internal and cannot stall.
     ret = HAL_I2C_Master_Receive(&hi2c1, I2C1Address, data, 1, HAL_MAX_DELAY);
     if (ret != HAL_OK)
     {
         printf("I2C Rx Error on read byte\r\n");
         return 0;
     }
 
     return *data;
 }
 
 /** I2C_WriteReg(I2CAddress, deviceRegisterAddress, data)
  *
  * Writes one device register on chosen I2C device.
  *
  * @param   I2CAddress              (unsigned char) 7-bit address of I2C device
  *                                                  wished to interact with.
  * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
  *                                                  device.
  * @param   data                    (uint8_t)       Data wished to be written to
  *                                                  register.
  * @return                          (unsigned char) [SUCCESS, ERROR]
  */
 unsigned char I2C1_WriteReg(
     unsigned char I2C1Address,
     unsigned char deviceRegisterAddress,
     uint8_t data
 )
 {
     HAL_StatusTypeDef ret;
     I2C1Address = I2C1Address << 1; // Use 8-bit address.
 
     ret = HAL_I2C_Mem_Write(
         &hi2c1,
         I2C1Address,
         deviceRegisterAddress,
         I2C_MEMADD_SIZE_8BIT,
         &data,
         1,
         HAL_MAX_DELAY
     );
     if (ret != HAL_OK)
     {
         printf("I2C Tx Error on write data\r\n");
         return ERROR;
     }
 
     return SUCCESS;   
 }
 
 /** I2C_ReadInt(I2CAddress, deviceRegisterAddress, isBigEndian)
  *
  * Reads two sequential registers to build a 16-bit value. isBigEndian dictates
  * whether the first bits are either the high or low bits of the value.
  *
  * @param   I2C1Address              (char)  7-bit address of I2C device wished
  *                                          to interact with.
  * @param   deviceRegisterAddress   (char)  8-bit lower address of register on
  *                                          device.
  * @param   isBigEndian             (char)  Boolean determining if device is big
  *                                          or little endian.
  * @return                          (int)   [SUCCESS, ERROR]
  */
 int I2C1_ReadInt(
     char I2C1Address,
     char deviceRegisterAddress,
     char isBigEndian
 )
 {
     short data = 0; // 16-bit return value.
     
     // Get first byte.
     unsigned char byte = I2C1_ReadRegister(I2C1Address, deviceRegisterAddress);
     if (isBigEndian)
     {
         data = byte << 8;
     } else {
         data = byte;
     }
 
     // Get second byte.
     byte = I2C1_ReadRegister(I2C1Address, deviceRegisterAddress + 1);
     if (isBigEndian)
     {
         data |= byte;
     } else {
         data |= byte << 8;
     }
     return data;
 }
 
 
 /**
  * @brief Update the MCP4725 DAC output using fast mode.
  * @param value 12-bit value (0-4095) representing the desired output voltage.
  */
 void MCP4725_setVoltage_I2C1(uint16_t value)
 {
     uint8_t data[2];
     
     // Build the two-byte fast-mode command.
     // 0x40 indicates fast mode, and the lower 4 bits of data[0] are the upper 4 bits of the 12-bit value.
     data[0] = 0x40 | ((value >> 8) & 0x0F);
     data[1] = value & 0xFF;
     
     HAL_StatusTypeDef ret = HAL_I2C_Master_Transmit(&hi2c1, MCP4725_ADDRESS << 1, data, 2, HAL_MAX_DELAY);
     if (ret != HAL_OK) {
         uint32_t errorCode = HAL_I2C_GetError(&hi2c1);
         printf("I2C Tx failed, HAL_StatusTypeDef=%d, ErrorCode=0x%lX\n", ret, errorCode);
     }
 }
 
 
 /**
  * @brief Scan the I2C bus for devices.
  * @param hi2c  Pointer to an initialized I2C_HandleTypeDef (e.g., &hi2c1 or &hi2c1).
  */
 void I2C1_ScanBus(void)
 {
     printf("Starting I2C1 scan...\r\n");
     HAL_StatusTypeDef ret;
     
     for (uint8_t addr = 1; addr < 128; addr++)
     {
         // The STM32 HAL expects the 8-bit address, so we shift our 7-bit address by 1.
         // "Trials = 1" means we try once; "Timeout = 100" is 100ms per attempt (tweak as desired).
         ret = HAL_I2C_IsDeviceReady(&hi2c1, addr << 1, 1, 100);
         if (ret == HAL_OK)
         {
             // We got an ACK at "addr"
             printf("I2C device found at 7-bit address 0x%02X\r\n", addr);
         }
     }
     printf("I2C1 scan complete.\r\n");
 }