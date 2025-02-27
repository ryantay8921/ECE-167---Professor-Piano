
#include "stm32f4xx_hal.h"
#include "I2S.h"
#include "Board.h"
#include <math.h>
#include <stdio.h>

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

int main(void)
{
    generate_sine_wave(sine_wave, WAVE_SIZE, WAVE_AMPLITUDE, SINE_FREQUENCY, SAMPLE_RATE);
    BOARD_Init();
    I2S_Init();

    for (int i = 0; i < WAVE_SIZE; i++) {
        stereo_buffer[2*i + 0] = sine_wave[i]; // Left
        stereo_buffer[2*i + 1] = sine_wave[i]; // Right
    }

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
}
