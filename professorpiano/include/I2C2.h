/**
 * @file    I2C2.c
 * @author  Adam Korycki
 *
 * @date    3 Oct 2023
 */

#ifndef I2C2_H
#define	I2C2_H


/** I2C2_Init()
 *
 * Initializes the I2C2 System at standard speed (100Kbps).
 *
 * @return SUCCESS or ERROR
 */
int8_t I2C2_Init(void);

/** I2C2_ReadRegister(I2C2Address, deviceRegisterAddress)
 *
 * Reads one device register on chosen I2C2 device.
 *
 * @param   I2C2Addresss             (unsigned char) 7-bit address of I2C2 device
 *                                                  wished to interact with.
 * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
 *                                                  device.
 * @return                          (unsigned char) Value at register or 0.
 */
unsigned char I2C2_ReadRegister(unsigned char I2C2Address,unsigned char deviceRegisterAddress);

/** I2C2_WriteReg(I2C2Address, deviceRegisterAddress, data)
 *
 * Writes one device register on chosen I2C2 device.
 *
 * @param   I2C2Address              (unsigned char) 7-bit address of I2C2 device
 *                                                  wished to interact with.
 * @param   deviceRegisterAddress   (unsigned char) 8-bit address of register on
 *                                                  device.
 * @param   data                    (uint8_t)       Data wished to be written to
 *                                                  register.
 * @return                          (unsigned char) [SUCCESS, ERROR]
 */
unsigned char I2C2_WriteReg(unsigned char I2C2Address, unsigned char deviceRegisterAddress, uint8_t data);

/** I2C2_ReadInt(I2C2Address, deviceRegisterAddress, isBigEndian)
 *
 * Reads two sequential registers to build a 16-bit value. isBigEndian dictates
 * whether the first bits are either the high or low bits of the value.
 *
 * @param   I2C2Addresss             (char)  7-bit address of I2C2 device wished
 *                                          to interact with.
 * @param   deviceRegisterAddress   (char)  8-bit lower address of register on
 *                                          device.
 * @param   isBigEndian             (char)  Boolean determining if device is big
 *                                          or little endian.
 * @return                          (int)   [SUCCESS, ERROR]
 */
int I2C2_ReadInt(char I2C2Address, char deviceRegisterAddress, char isBigEndian);



#define MCP4725_ADDRESS 0x60  // Change if your board uses a different address

/**
 * @brief Update the MCP4725 DAC output using fast mode.
 * @param value 12-bit value (0-4095) representing the desired output voltage.
 */
void MCP4725_setVoltage_I2C2(uint16_t value);
void I2C2_ScanBus(void);

#endif
