
#include "stm32f4xx_hal.h"
#include "I2S.h"
#include "Board.h"
#include <math.h>
#include <stdio.h>
#include <BNO055.h>

#define SAMPLE_RATE     46800  // I2S sample rate (Hz)
#define SINE_FREQUENCY  260   // Desired sine wave frequency (Hz)
#define WAVE_SIZE       1024  // Number of samples in lookup table
#define WAVE_AMPLITUDE  32767  // Peak amplitude for 16-bit audio


// int SINE_FREQUENCY = SINE_FREQUENCY_RAW*0.649; // Compute frequency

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
void generate_sine_wave(int16_t *wave, uint16_t size, int16_t amplitude, double  freq, double  sampleRate)
{
    double phaseInc = 2.0 * M_PI * freq / sampleRate; // Phase increment per sample
    double phase = 0.0;

    for (uint16_t i = 0; i < size; i++) {
        wave[i] = (int16_t)(amplitude * sin(phase));
        phase += phaseInc;
    }
}
#define OCTAVE_THRESHOLD_ANGLE 20  // Change this to adjust sensitivity
#define OCTAVE_THRESHOLD_ACCEL 0.5 // Adjust based on real-world testing
#define DRIFT_CORRECTIONZ 0.00001 // Small drift correction


int currentOctave = 4;  // Start in middle octave

// Function to determine octave change
void updateOctave(float angleZ, float accelX)
{
    bool moveRight = (angleZ > OCTAVE_THRESHOLD_ANGLE) || (accelX > OCTAVE_THRESHOLD_ACCEL);
    bool moveLeft = (angleZ < -OCTAVE_THRESHOLD_ANGLE) || (accelX < -OCTAVE_THRESHOLD_ACCEL);

    // Ensure octave changes only when movement is strong enough
    if (moveRight && !moveLeft)
    {
        currentOctave++;
        printf("Octave Up! Current Octave: %d\n", currentOctave);
    }
    else if (moveLeft && !moveRight)
    {
        currentOctave--;
        printf("Octave Down! Current Octave: %d\n", currentOctave);
    }
}

int main(void)
{
    generate_sine_wave(sine_wave, WAVE_SIZE, WAVE_AMPLITUDE, SINE_FREQUENCY, SAMPLE_RATE);
    BOARD_Init();
    I2S_Init();
<<<<<<< HEAD

    for (int i = 0; i < WAVE_SIZE; i++) {
        stereo_buffer[2*i + 0] = sine_wave[i]; // Left
        stereo_buffer[2*i + 1] = sine_wave[i]; // Right
    }

=======
    BNO055_Init();
>>>>>>> 1da499b3c4681af590ffa61de0b8a04333b59478
    if (hi2s1.State == HAL_I2S_STATE_READY) {
        printf("I2S initialized successfully.\n");
    } else {
        printf("I2S initialization failed.\n");
    }

    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)stereo_buffer, 2 * WAVE_SIZE) != HAL_OK) {
        printf("DMA transmit error, ErrorCode: %lu\n", hi2s1.ErrorCode);
        Error_Handler_2();
    }

    
    while (1)
    {
        printf("Streaming %d Hz sine wave at %ld Hz sample rate...\n",
            SINE_FREQUENCY, HAL_RCC_GetSysClockFreq());
        HAL_Delay(1000);
    }
<<<<<<< HEAD

    // #define PI 3.14159265358979323846
    // #define TAU (2.0 * PI)
    
    // void loop() {
    //     HAL_StatusTypeDef res;
    //     int16_t signal[46876];
    //     int nsamples = sizeof(signal) / sizeof(signal[0]);
    
    //     int i = 0;
    //     while(i < nsamples) {
    //         double t = ((double)i/2.0)/((double)nsamples);
    //         signal[i] = 32767*sin(100.0 * TAU * t); // left
    //         signal[i+1] = signal[i]; // right
    //         i += 2;
    //     }
    
    //     while(1) {
    //         res = HAL_I2S_Transmit(&hi2s1, (uint16_t*)signal, nsamples, HAL_MAX_DELAY);
    //         if(res != HAL_OK) {
    //             printf("I2S - ERROR, res = %d!\r\n", res);
    //             break;
    //         }
    //     }
    // }

    // while(1){
    //     loop();
    // }
=======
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
    updateOctave(300*angleZ, Scaled_X);

    HAL_Delay(100);  // Adjust delay to prevent excessive octave changes
    #endif // OCTAVE_TEST
>>>>>>> 1da499b3c4681af590ffa61de0b8a04333b59478
}
}