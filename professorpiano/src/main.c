#include "stm32f4xx_hal.h"
#include "I2S.h"
#include "Board.h"
#include <math.h>
#include <stdio.h>

/*---------------------------------------------------------
 * Adjust these #defines to change your wave parameters.
 *---------------------------------------------------------*/
#define SAMPLE_RATE     48000.0     // Your actual I2S sample rate (Hz)
#define SINE_FREQUENCY  2000     // Desired sine wave frequency (Hz)
#define WAVE_SIZE       1024         // Number of samples in lookup table
#define WAVE_AMPLITUDE  32767       // Peak amplitude for 16-bit audio

// Global sine wave lookup table
int16_t sine_wave[WAVE_SIZE];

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
    // 1. Generate a sine wave at your desired frequency
    generate_sine_wave(sine_wave, WAVE_SIZE, WAVE_AMPLITUDE, SINE_FREQUENCY, SAMPLE_RATE);

    // 2. Initialize the board & other peripherals
    BOARD_Init();
    printf("Board Initialized\n");

    I2S_Init();
    if (hi2s1.State == HAL_I2S_STATE_READY) {
        printf("I2S initialized successfully.\n");
    } else {
        printf("I2S initialization failed.\n");
    }

    // 3. Start transmitting the waveform in circular DMA mode (non-blocking)
    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)sine_wave, WAVE_SIZE) != HAL_OK) {
        printf("DMA transmit error, ErrorCode: %lu\n", hi2s1.ErrorCode);
        Error_Handler_2();
    }

    // 4. Main loop
    while (1)
    {
        // For demo, print something periodically
        printf("Streaming %d Hz sine wave at %0.1f Hz sample rate...\n", SINE_FREQUENCY, SAMPLE_RATE);
        HAL_Delay(1000);
    }
}
