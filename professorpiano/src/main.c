#include "stm32f4xx_hal.h"
#include "Board.h"
#include "I2S.h"
#include "I2C.h"
#include "ADC.h"
#include <BNO055_A.h>
#include <ADC.h>
#include <timers.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <wav_packet_reader.h>
#include <Piezo_File.h>
#include <math.h>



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
// #define OCTAVE_TEST

// #define I2S_test
#define I2S
// #define I2C

// #define PIEZO
// // #define PIEZO_TELEPLOT
// #define PIEZO_FREEPLAY
// // #define HAPPY_BIRTHDAY
// Global Variables *********************************************************************

// **************************************************************************************


<<<<<<< HEAD
//     for (uint16_t i = 0; i < size; i++)
//     {
//         wave[i] = (int16_t)(amplitude * sin(phase));
//         phase += phaseInc;
//     }
// }
#define OCTAVE_THRESHOLD_GYRO 90  // Change this to adjust sensitivity
#define OCTAVE_THRESHOLD_ACCEL 800 // Adjust based on real-world testing
#define DRIFT_CORRECTIONZ 0.00001  // Small drift correction
=======

#define OCTAVE_THRESHOLD_ANGLE 12 // Change this to adjust sensitivity
#define OCTAVE_THRESHOLD_ACCEL .4 // Adjust based on real-world testing
#define DRIFT_CORRECTIONZ 0.00001 // Small drift correction
>>>>>>> refs/remotes/origin/master
#define DRIFT_CORRECTIONX 0.0001  // Small drift correction
#define DRIFT_CORRECTIONY 0.00001 // Small drift correction
#define KEY_THRESHOLD_GYRO 20

#define SAMPLE_SIZE 10 // Reduced sample size for faster response
#define DT 0.00001     // Time step in seconds

// #ifdef OCTAVE_TEST
// Arrays to store previous readings
float gyroX_samples[SAMPLE_SIZE] = {0};
float gyroY_samples[SAMPLE_SIZE] = {0};
float gyroZ_samples[SAMPLE_SIZE] = {0};

float prevX = 0, prevY = 0, prevZ = 0; // Store previous gyro readings
float angleX = 0, angleY = 0, angleZ = 0;
int sample_index = 0; // Renamed index to avoid conflict

float trapezoidal_average(float *samples, float new_value)
{
    // Store the new value
    samples[sample_index] = new_value;

    // Compute average of previous and new value
    float avg = (samples[(sample_index - 1 + SAMPLE_SIZE) % SAMPLE_SIZE] + new_value) * 0.5;

    // Move to next index
    sample_index = (sample_index + 1) % SAMPLE_SIZE;

    return avg;
}

int currentOctave = 2; // Start in middle octave

#define OCTAVE_CHANGE_COOLDOWN 300 // Cooldown in milliseconds
#define OCTAVE_HYSTERESIS 50        // Prevents small oscillations from triggering changes

int lastOctaveChangeTime = 0; // Store last change timestamp
// #endif

void updateOctave(float gyroX, float accelX)
{
    uint32_t currentTime = HAL_GetTick();
    bool moveRight = (gyroX > OCTAVE_THRESHOLD_GYRO) || (accelX > OCTAVE_THRESHOLD_ACCEL);
    bool moveLeft = (gyroX < -OCTAVE_THRESHOLD_GYRO) || (accelX < -OCTAVE_THRESHOLD_ACCEL);

    if (currentTime - lastOctaveChangeTime > OCTAVE_CHANGE_COOLDOWN)
    {
        if (moveRight && !moveLeft)
        {
<<<<<<< HEAD
            if (currentOctave < 3)
=======
            if (currentOctave < 7) // Prevent going above 7
>>>>>>> refs/remotes/origin/master
            {
                currentOctave++;
                printf("Octave Up! Current Octave: %d\n", currentOctave);
                lastOctaveChangeTime = currentTime;
            }
 
        }
        else if (moveLeft && !moveRight)
        {
<<<<<<< HEAD
            if (currentOctave > 1)
=======
            if (currentOctave > 1) // Prevent going below 1
>>>>>>> refs/remotes/origin/master
            {
                currentOctave--;
                printf("Octave Down! Current Octave: %d\n", currentOctave);
                lastOctaveChangeTime = currentTime;
            }
 
        }
    }
}
// #endif // OCTAVE_TEST

<<<<<<< HEAD



int main(void){
    BOARD_Init();
    BNO055_Init();
#ifdef I2S_test

    generate_sine_wave(sine_wave, WAVE_SIZE, WAVE_AMPLITUDE, SINE_FREQUENCY, SAMPLE_RATE);
=======
int main(void)
{
>>>>>>> refs/remotes/origin/master
    BOARD_Init();
    ADC_Init();
    TIMER_Init();
    I2S_Init();
    BNO055_Init();
#ifdef I2S
    InitSineTable();
    startVoice(0, 500.0f, 0.5f);
    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t*)i2sTxBuffer, AUDIO_BUFFER_SIZE) != HAL_OK)
    {
        Error_Handler();
    }
    while (1)
    {
        // Read gyroscope values
        float rawX = (BNO055_ReadGyroX() - 18.19) / 2.98;
        float rawY = (BNO055_ReadGyroY()) / 2.98;
        float rawZ = (BNO055_ReadGyroZ() - 9.52) / 8.4;

        float filteredZ = trapezoidal_average(gyroZ_samples, rawZ) - DRIFT_CORRECTIONZ * (HAL_GetTick());
        angleZ += ((filteredZ + prevZ) * 0.5 * DT);
        prevZ = filteredZ;

        // Read accelerometer values
        float Scaled_X = (float)BNO055_ReadAccelX() / 900.0;

        // Call the function to check for octave changes
        updateOctave(300 * angleZ, Scaled_X);

        HAL_Delay(100); // Adjust delay to prevent excessive octave changes
    }
#endif

#ifdef OCTAVE_TEST
<<<<<<< HEAD
while (TRUE)
{
    while (TRUE)
    {
        float rawX = (BNO055_ReadGyroX() - 18.19) / 2.98;
        float rawZ = (BNO055_ReadGyroZ() - 9.52) / 8.4;
        float rawAccelX = BNO055_ReadAccelX();

        float filteredX = trapezoidal_average(gyroX_samples, rawX) - DRIFT_CORRECTIONX * (HAL_GetTick());
        float filteredZ = trapezoidal_average(gyroZ_samples, rawZ) - DRIFT_CORRECTIONZ * (HAL_GetTick());

        angleX += ((filteredX + prevX) * 0.5 * DT);
        angleZ += ((filteredZ + prevZ) * 0.5 * DT);

        prevX = filteredX;
        prevZ = filteredZ;

        updateOctave(angleX, rawAccelX);

    }
}
  //  HAL_Delay(100); // Adjust delay to prevent excessive octave changes
=======
    while (TRUE)
    {
        // Read gyroscope values
        float rawX = (BNO055_ReadGyroX() - 18.19) / 2.98;
        float rawY = (BNO055_ReadGyroY()) / 2.98;
        float rawZ = (BNO055_ReadGyroZ() - 9.52) / 8.4;

        float filteredZ = trapezoidal_average(gyroZ_samples, rawZ) - DRIFT_CORRECTIONZ * (HAL_GetTick());
        angleZ += ((filteredZ + prevZ) * 0.5 * DT);
        prevZ = filteredZ;

        // Read accelerometer values
        float Scaled_X = (float)BNO055_ReadAccelX() / 900.0;

        // Call the function to check for octave changes
        updateOctave(300 * angleZ, Scaled_X);

        HAL_Delay(100); // Adjust delay to prevent excessive octave changes
    }
>>>>>>> refs/remotes/origin/master
#endif // OCTAVE_TEST

#ifdef PIEZO
    // int i = 0;

    while (1)
    {
        uint32_t currentTime = TIMERS_GetMilliSeconds();

        // Read all fingers
        uint16_t Piezo_Read_Index[5] = {
            ADC_Read(PIEZO_R_THUMB_PIN),
            ADC_Read(PIEZO_R_INDEX_PIN),
            ADC_Read(PIEZO_R_MIDDLE_PIN),
            ADC_Read(PIEZO_R_RING_PIN),
            ADC_Read(PIEZO_R_PINKY_PIN)};

#ifdef PIEZO_FREEPLAY
        // PiezoMovingPeakDetector(Piezo_Read_Index);

        // Process all fingers
        for (int i = 0; i < 5; i++)
        {
            uint16_t peak = PiezoMovingPeakDetector(Piezo_Read_Index[i], (Finger_t)i, currentTime);
        }
#endif // PIEZO_FREEPLAY

#ifdef PIEZO_TELEPLOT
        printf(">Thumb:%d\n", Piezo_Read_Thumb);
        printf(">Index:%d\n", Piezo_Read_Index);
        printf(">Middle:%d\n", Piezo_Read_Middle);
        printf(">Ring:%d\n", Piezo_Read_Ring);
        printf(">Pinky:%d\n", Piezo_Read_Pinky);
#endif // PIEZO_TELEPLOT

#ifdef HAPPY_BIRTHDAY
        Happy_Birthday();
#endif // HAPPY_BIRTHDAY

        HAL_Delay(20);
        // i++;
    }
#endif // PIEZO
}


