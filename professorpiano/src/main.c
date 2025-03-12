#include "stm32f4xx_hal.h"
#include "Board_2.h"
#include "I2S.h"
#include "I2C_2.h"
#include "ADC.h"
#include <BNO055_2.h>
#include <ADC.h>
#include <timers.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <wav_packet_reader.h>
#include <Piezo_File.h>
#include <math.h>
#include <Octave.h>

// PINOUTS ******************************************************************************
// #define PIEZO_R_INDEX_PIN ADC_1 // Pin 37 - Piezo Sensor (ADC_1)

// DEFINE VARIABLES *********************************************************************
// #define DESIRED_FREQUENCY   293.7      // B3
// #define DESIRED_FREQUENCY   261.6      // C4
// #define DESIRED_FREQUENCY   246.9      // D4
// #define DESIRED_FREQUENCY 440 // C4

// PIEZO ----------
// #define WhiteKey 100
// #define BlackKey 60
// DEFINE TESTS *************************************************************************
#define OCTAVE_TEST

// #define I2S_test
// #define I2S
// #define I2C

// #define PIEZO
// #define PIEZO_TELEPLOT
// #define PIEZO_FREEPLAY
// #define HAPPY_BIRTHDAY

// Global Variables *********************************************************************

// **************************************************************************************

#ifndef EXCLUDE_MAIN
int main(void)
{
    BOARD_Init_2();
    ADC_Init();
    TIMER_Init();
    I2S_Init();
    BNO055_Init_2(BNO055_ADDRESS_A);
    // BNO055_Init_2(BNO055_ADDRESS_B);
    InitSineTable();
    LEDS_Init();

    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)i2sTxBuffer, AUDIO_BUFFER_SIZE) != HAL_OK)
    {
        Error_Handler_3();
    }
#ifdef I2S
    startVoice(0, 261.6f, 0.25f);
    startVoice(1, 329.6f, 0.25f);
    startVoice(2, 392.0f, 0.25f);
    startVoice(3, 523.3f, 0.25f);
    while (1)
    {
<<<<<<< HEAD
        printf("A: X: %d, Y: %d, Z: %d;B: X: %d, Y:%d, Z:%d\n", BNO055_ReadAccelX_2(BNO055_ADDRESS_A), BNO055_ReadAccelY_2(BNO055_ADDRESS_A), BNO055_ReadAccelZ_2(BNO055_ADDRESS_A), BNO055_ReadAccelX_2(BNO055_ADDRESS_B), BNO055_ReadAccelY_2(BNO055_ADDRESS_B), BNO055_ReadAccelZ_2(BNO055_ADDRESS_B));
=======
        printf("A: X: %d, Y: %d, Z: %d; B: X: %d, Y:%d, Z:%d\n", BNO055_ReadAccelX_2(BNO055_ADDRESS_A),BNO055_ReadAccelY_2(BNO055_ADDRESS_A), BNO055_ReadAccelZ_2(BNO055_ADDRESS_A), BNO055_ReadAccelX_2(BNO055_ADDRESS_B), BNO055_ReadAccelY_2(BNO055_ADDRESS_B), BNO055_ReadAccelZ_2(BNO055_ADDRESS_B));
>>>>>>> c77710e3008b74dd990ece6d80ee5bc5194d2156
        HAL_Delay(100);
    }
#endif

#ifdef OCTAVE_TEST
    while (TRUE)
    {
        updateOctave();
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

        printf(">Thumb:%d\n", ADC_Read(PIEZO_R_THUMB_PIN));
        printf(">Index:%d\n", ADC_Read(PIEZO_R_INDEX_PIN));
        printf(">Middle:%d\n", ADC_Read(PIEZO_R_MIDDLE_PIN));
        printf(">Ring:%d\n", ADC_Read(PIEZO_R_RING_PIN));
        printf(">Pinky:%d\n", ADC_Read(PIEZO_R_PINKY_PIN));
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