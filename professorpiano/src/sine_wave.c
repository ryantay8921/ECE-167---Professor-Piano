#include <sine_wave.h>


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