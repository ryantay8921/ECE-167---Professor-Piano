
#include "stm32f4xx_hal.h"
#include "I2S.h"
#include "Board.h"
#include <math.h>
#include <stdio.h>
#include <BNO055.h>
#include <stdbool.h>

#define SAMPLE_RATE         48100    // I2S sample rate in Hz
#define DESIRED_FREQUENCY   110      // Target sine wave frequency in Hz
#define WAVE_SIZE          ((uint16_t)(SAMPLE_RATE / DESIRED_FREQUENCY + 0.5))
#define WAVE_AMPLITUDE 32767 // Peak amplitude for 16-bit audio

// #define OCTAVE_TEST
#define I2S_test


// Global sine wave lookup table
int16_t sine_wave[WAVE_SIZE];
int16_t stereo_buffer[2 * WAVE_SIZE]; // Stereo buffer (L/R interleaved)

/**
 * @brief Generate a sine wave lookup table of a specific frequency.
 * @param wave       Pointer to the output buffer
 * @param size       Number of samples in the table
 * @param amplitude  Peak amplitude of the waveform
 * @param freq       Frequency of the sine wave in Hz
 * @param sampleRate The sample rate in Hz (e.g., 48000)
 */
void generate_sine_wave(int16_t *wave, uint16_t size, int16_t amplitude)
{
    for (uint16_t i = 0; i < size; i++)
    {
        double phase = (2.0 * M_PI * i) / size; // Phase from 0 to 2π
        wave[i] = (int16_t)(amplitude * sin(phase));
    }
}

#define OCTAVE_THRESHOLD_ANGLE 12  // Change this to adjust sensitivity
#define OCTAVE_THRESHOLD_ACCEL .4 // Adjust based on real-world testing
#define DRIFT_CORRECTIONZ 0.00001  // Small drift correction
#define DRIFT_CORRECTIONX 0.0001  // Small drift correction
#define DRIFT_CORRECTIONY 0.00001 // Small drift correction

#define SAMPLE_SIZE 10            // Reduced sample size for faster response
#define DT 0.00001                // Time step in seconds

// Arrays to store previous readings
float gyroX_samples[SAMPLE_SIZE] = {0};
float gyroY_samples[SAMPLE_SIZE] = {0};
float gyroZ_samples[SAMPLE_SIZE] = {0};

float prevX = 0, prevY = 0, prevZ = 0; // Store previous gyro readings
float angleX = 0, angleY = 0, angleZ = 0;
int index = 0;

float trapezoidal_average(float *samples, float new_value)
{
    // Store the new value
    samples[index] = new_value;

    // Compute average of previous and new value
    float avg = (samples[(index - 1 + SAMPLE_SIZE) % SAMPLE_SIZE] + new_value) * 0.5;

    // Move to next index
    index = (index + 1) % SAMPLE_SIZE;

    return avg;
}

int currentOctave = 4; // Start in middle octave

#define OCTAVE_CHANGE_COOLDOWN 500 // Cooldown in milliseconds
#define OCTAVE_HYSTERESIS 5        // Prevents small oscillations from triggering changes

int lastOctaveChangeTime = 0; // Store last change timestamp

void updateOctave(float angleZ, float accelX)
{
    uint32_t currentTime = HAL_GetTick();

    // Hysteresis: Only update if change is large enough
    bool moveRight = (angleZ > OCTAVE_THRESHOLD_ANGLE + OCTAVE_HYSTERESIS) || (accelX > OCTAVE_THRESHOLD_ACCEL + 0.1);
    bool moveLeft = (angleZ < -OCTAVE_THRESHOLD_ANGLE - OCTAVE_HYSTERESIS) || (accelX < -OCTAVE_THRESHOLD_ACCEL - 0.1);

    // Check cooldown timer
    if (currentTime - lastOctaveChangeTime > OCTAVE_CHANGE_COOLDOWN)
    {
        if (moveRight && !moveLeft)
        {
            if (currentOctave < 7)  // Prevent going above 7
            {
                currentOctave++;
                printf("Octave Up! Current Octave: %d\n", currentOctave);
                lastOctaveChangeTime = currentTime; // Reset cooldown
            }
            else
            {
                printf("Already at highest octave (7)\n");
            }
        }
        else if (moveLeft && !moveRight)
        {
            if (currentOctave > 1)  // Prevent going below 1
            {
                currentOctave--;
                printf("Octave Down! Current Octave: %d\n", currentOctave);
                lastOctaveChangeTime = currentTime; // Reset cooldown
            }
            else
            {
                printf("Already at lowest octave (1)\n");
            }
        }
    }
}


int main(void){
    BOARD_Init();
#ifdef I2S_test

    BNO055_Init();
    generate_sine_wave(sine_wave, WAVE_SIZE, WAVE_AMPLITUDE);
    I2S_Init();
    // uint16_t constantValue = 0x0FFF;  // Example constant value

    for (int i = 0; i < WAVE_SIZE; i++)
    {
        stereo_buffer[2 * i + 0] = sine_wave[i]; // Left
        stereo_buffer[2 * i + 1] = sine_wave[i]; // Right
    }

    if (hi2s1.State == HAL_I2S_STATE_READY)
    {
        printf("I2S initialized successfully.\n");
    }
    else
    {
        printf("I2S initialization failed.\n");
    }
    // if (HAL_I2S_Transmit_DMA(&hi2s1, &constantValue, 1) != HAL_OK)
    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)sine_wave, 1 * WAVE_SIZE) != HAL_OK)
    // if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)stereo_buffer, 2 * WAVE_SIZE) != HAL_OK)
    {
        printf("DMA transmit error, ErrorCode: %lu\n", hi2s1.ErrorCode);
        Error_Handler_2();
    }

    while (1)
    {
        printf("Streaming %d Hz sine wave at %ld Hz sample rate...\n",
            DESIRED_FREQUENCY, HAL_RCC_GetSysClockFreq());
        HAL_Delay(1000);
    }
#endif

#ifdef OCTAVE_TEST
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
#endif // OCTAVE_TEST
}
