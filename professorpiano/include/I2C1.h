/**
 * @file    I2C1.c
 * @author  Adam Korycki
 *
 * @date    3 Oct 2023
 */

 #ifndef I2C1_H
 #define I2C1_H
 
 
 /** I2C1_Init()
  *
  * Initializes the I2C1 System at standard speed (100Kbps).
  *
  * @return SUCCESS or ERROR
  */
 int8_t I2C1_Init(void);
 
 /** I2C1_ReadRegister(I2C1Address, deviceRegisterAddress)
  *
  * Reads one device register on chosen I2C1 device.
  *
  * @param   I2C1Addresss             (unsigned char) 7-bit address of I2C1 device
  *                                                  wished to interact with.
  * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
  *                                                  device.
  * @return                          (unsigned char) Value at register or 0.
  */
 unsigned char I2C1_ReadRegister(unsigned char I2C1Address,unsigned char deviceRegisterAddress);
 
 /** I2C1_WriteReg(I2C1Address, deviceRegisterAddress, data)
  *
  * Writes one device register on chosen I2C1 device.
  *
  * @param   I2C1Address              (unsigned char) 7-bit address of I2C1 device
  *                                                  wished to interact with.
  * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
  *                                                  device.
  * @param   data                    (uint8_t)       Data wished to be written to
  *                                                  register.
  * @return                          (unsigned char) [SUCCESS, ERROR]
  */
 unsigned char I2C1_WriteReg(unsigned char I2C1Address, unsigned char deviceRegisterAddress, uint8_t data);
 
 /** I2C1_ReadInt(I2C1Address, deviceRegisterAddress, isBigEndian)
  *
  * Reads two sequential registers to build a 16-bit value. isBigEndian dictates
  * whether the first bits are either the high or low bits of the value.
  *
  * @param   I2C1Addresss             (char)  7-bit address of I2C1 device wished
  *                                          to interact with.
  * @param   deviceRegisterAddress   (char)  8-bit lower address of register on
  *                                          device.
  * @param   isBigEndian             (char)  Boolean determining if device is big
  *                                          or little endian.
  * @return                          (int)   [SUCCESS, ERROR]
  */
 int I2C1_ReadInt(char I2C1Address, char deviceRegisterAddress, char isBigEndian);
 
 
 
 #define MCP4725_ADDRESS 0x60  // Change if your board uses a different address
 
 /**
  * @brief Update the MCP4725 DAC output using fast mode.
  * @param value 12-bit value (0-4095) representing the desired output voltage.
  */
 void MCP4725_setVoltage_I2C1(uint16_t value);
 void I2C1_ScanBus(void);

 #endif