#include "stm32f4xx_hal.h"
#include "Board_2.h"
#include "I2S.h"
#include "I2C_2.h"
#include "ADC_2.h"
#include "GPIO_2.h"
#include "BNO055_2.h"
#include <timers.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <wav_packet_reader.h>
#include <Piezo_File.h>
#include <math.h>
#include <DFRobot_LCD.h>
#include <Octave.h>

// PINOUTS ******************************************************************************
// #define INDEX_PIN ADC_1 // Pin 37 - Piezo Sensor (ADC_1)

// DEFINE VARIABLES *********************************************************************


// PIEZO ----------
// #define WhiteKey 100
// #define BlackKey 60
// DEFINE TESTS *************************************************************************
// #define OCTAVE_TEST

#define I2S

// #define PIEZO
// #define PIEZO_TELEPLOT
// #define PIEZO_FREEPLAY
// #define HAPPY_BIRTHDAY

// Global Variables *********************************************************************

// **************************************************************************************
DFRobot_RGBLCD_t myLCD;

#ifndef EXCLUDE_MAIN
int main(void)
{
    BOARD_Init_2();
    GPIO_Init_2();
    ADC_Init_2();
    TIMER_Init();
    I2S_Init();
    BNO055_Init_2(BNO055_ADDRESS_A);
    BNO055_Init_2(BNO055_ADDRESS_B);
    InitSineTable();
    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)i2sTxBuffer, AUDIO_BUFFER_SIZE) != HAL_OK)
    {
        Error_Handler_3();
    }


#ifdef I2S
    startVoice(0, 261.6f, 0.25f);
    startVoice(1, 329.6f, 0.25f);
    startVoice(2, 392.0f, 0.25f);
    startVoice(3, 523.3f, 0.25f);
    GPIO_WritePin_2(GPIO_0, HIGH);  
    GPIO_WritePin_2(GPIO_1, HIGH);  
    GPIO_WritePin_2(GPIO_2, HIGH);  
    GPIO_WritePin_2(GPIO_3, HIGH);  
    GPIO_WritePin_2(GPIO_4, HIGH);  
    GPIO_WritePin_2(GPIO_5, HIGH);  
    GPIO_WritePin_2(GPIO_6, HIGH);  

    // Initialize the LCD with 16 columns, 2 rows, standard addresses:
    DFRobot_RGBLCD_Init(&myLCD, 16, 2, LCD_ADDRESS, RGB_ADDRESS);
    DFRobot_RGBLCD_Clear(&myLCD);
    DFRobot_RGBLCD_SetColor(&myLCD, BLUE);

    DFRobot_RGBLCD_SetCursor(&myLCD, 0, 0);
    DFRobot_RGBLCD_Print(&myLCD, "Professor Piano");
    DFRobot_RGBLCD_SetCursor(&myLCD, 0, 10);
    DFRobot_RGBLCD_Print(&myLCD, "ECE 167");


    while (1)
    {
        // printf("ADC: %d\n", ADC_Read_2(ADC_6));
        // printf("A: X: %d, Y: %d, Z: %d; B: X: %d, Y:%d, Z:%d\n", BNO055_ReadAccelX_2(BNO055_ADDRESS_A),BNO055_ReadAccelY_2(BNO055_ADDRESS_A), BNO055_ReadAccelZ_2(BNO055_ADDRESS_A), BNO055_ReadAccelX_2(BNO055_ADDRESS_B), BNO055_ReadAccelY_2(BNO055_ADDRESS_B), BNO055_ReadAccelZ_2(BNO055_ADDRESS_B));
        // printf("A: X: %d, Y: %d, Z: %d; B: X: %d, Y:%d, Z:%d; ADC: %d\n", BNO055_ReadAccelX_2(BNO055_ADDRESS_A),BNO055_ReadAccelY_2(BNO055_ADDRESS_A), BNO055_ReadAccelZ_2(BNO055_ADDRESS_A), BNO055_ReadAccelX_2(BNO055_ADDRESS_B), BNO055_ReadAccelY_2(BNO055_ADDRESS_B), BNO055_ReadAccelZ_2(BNO055_ADDRESS_B), ADC_Read_2(ADC_6));
        // DFRobot_RGBLCD_SetCursor(&myLCD, 0, 0);
        // int16_t BNO_A = BNO055_ReadAccelX_2(BNO055_ADDRESS_A);
        // char textBuf_A[20];
        // sprintf(textBuf_A, "BNO_A: %d", BNO_A);
        // DFRobot_RGBLCD_Print(&myLCD, textBuf_A);
       

        DFRobot_RGBLCD_SetCursor(&myLCD, 0, 10);
        int16_t BNO_B = BNO055_ReadAccelX_2(BNO055_ADDRESS_B);
        char textBuf_B[20];
        sprintf(textBuf_B, "BNO_B: %d", BNO_B);

        // DFRobot_RGBLCD_Print(&myLCD, textBuf_B);
        HAL_Delay(10);
    }
#endif

#ifdef OCTAVE_TEST
    while (TRUE)
    {
        updateOctave(BNO055_ADDRESS_A);
        updateOctave(BNO055_ADDRESS_B);

    }

#endif // OCTAVE_TEST

#ifdef PIEZO
#ifdef PIEZO_CALIBRATE
    Piezo_Init();
#endif // PIEZO_CALIBRATE

    while (1)
    {

#ifdef PIEZO_FREEPLAY

        uint32_t currentTime = TIMERS_GetMilliSeconds();
        // PiezoMovingPeakDetector(Piezo_Read_Index);

        // Process all fingers
        for (int i = 1; i < 6; i++)
        {
            PiezoMovingPeakDetector(FINGER_PIN[i], (Finger_t)i, currentTime);
        }
#endif // PIEZO_FREEPLAY

#ifdef PIEZO_TELEPLOT

        printf(">Thumb:%d\n", ADC_Read_2(THUMB_PIN));
        printf(">Index:%d\n", ADC_Read_2(INDEX_PIN));
        printf(">Middle:%d\n", ADC_Read_2(MIDDLE_PIN));
        printf(">Ring:%d\n", ADC_Read_2(RING_PIN));
        printf(">Pinky:%d\n", ADC_Read_2(PINKY_PIN));
#endif // PIEZO_TELEPLOT

#if defined(SONG_TEST_SONG) || defined(HAPPY_BIRTHDAY_SONG)
        Happy_Birthday();
#endif // SONG_TEST_SONG || HAPPY_BIRTHDAY_SONG

#ifdef STATE_MACHINE

#endif // STATE_MACHINE

        HAL_Delay(20);
        // i++;
    }
#endif // PIEZO
}
#endif // EXCLUDE_MAIN