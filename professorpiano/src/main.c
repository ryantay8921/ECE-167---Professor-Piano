#include "stm32f4xx_hal.h"
#include "I2S.h"
#include "I2C.h"
#include "Board.h"
#include "ADC.h"
#include <stdio.h>
#include <BNO055_A.h>
#include <stdbool.h>
#include <wav_packet_reader.h>
#include <ADC.h>
#include <Piezo_File.h>
#include <timers.h>


#include "../../beep_stereo/beep_stereo_494_array.h"  //B4
#include "../../beep_stereo/beep_stereo_466_array.h"  //A4/B4
#include "../../beep_stereo/beep_stereo_440_array.h"  //A4
#include "../../beep_stereo/beep_stereo_415_array.h"  //G4/A4
#include "../../beep_stereo/beep_stereo_391_array.h"  //G4
#include "../../beep_stereo/beep_stereo_370_array.h"  //F4/G4
#include "../../beep_stereo/beep_stereo_349_array.h"  //F4
#include "../../beep_stereo/beep_stereo_330_array.h"  //E4
#include "../../beep_stereo/beep_stereo_311_array.h"  //D4/E4
#include "../../beep_stereo/beep_stereo_293_array.h"  //D4
#include "../../beep_stereo/beep_stereo_277_array.h"  //C4/D4
#include "../../beep_stereo/beep_stereo_261_array.h"  //C4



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
<<<<<<< HEAD
// #define PIEZO_TELEPLOT
// #define PIEZO_HYSTERESIS
// #define HAPPY_BIRTHDAY
=======
// // #define PIEZO_TELEPLOT
// #define PIEZO_FREEPLAY
// // #define HAPPY_BIRTHDAY
>>>>>>> b7b312caea358e7f17f0193bc7f05346b6158a68
// Global Variables *********************************************************************

// **************************************************************************************

#ifdef I2C
// Define sample rate and amplitude for the sine wave.
// For a 12-bit DAC (0-4095), you might want to use an amplitude of 2047 (for a ± swing)
// and then offset the sine wave by 2047 so that the values range from 0 to 4094.
const int32_t sample_rate = 480000;  // In Hz
const int16_t wave_amplitude = 2047; // Peak amplitude (half the DAC range)
const int16_t wave_offset = 2047;    // Offset to center sine wave in [0,4094]
#endif

<<<<<<< HEAD
void Play_Music(const uint8_t *wavData, uint32_t wavSize){
=======
void Play_Music(void)
{
#ifdef I2C
    int16_t desired_freq = DESIRED_FREQUENCY;
    int32_t sample_rate = 480000;
    int16_t wave_amplitude = 32767;
    uint16_t wave_size = ((sample_rate / desired_freq + 0.5));
    int16_t sine_buffer[wave_size];
    int16_t stereo_buffer[2 * wave_size]; // Stereo buffer (L/R interleaved)
    // Generate sine wave
    generate_sine_wave(sine_buffer, WAVE_SIZE, wave_amplitude);

#endif

#ifdef I2S
>>>>>>> b7b312caea358e7f17f0193bc7f05346b6158a68
    I2S_Init();
    WavInfo wavInfo;
    int err = parseWav(wavData, wavSize, &wavInfo);
    if (err != 0)
    {
        printf("WAV parse error: %d\n", err);
        Error_Handler_2();
    }
    printf("WAV Successfully Parsed: %d Hz, %d bits, %d channels, dataSize = %lu bytes\n",
           (int)wavInfo.sampleRate,
           (int)wavInfo.bitsPerSample,
           (int)wavInfo.numChannels,
           wavInfo.dataSize);

    if (hi2s1.State == HAL_I2S_STATE_READY)
    {
        printf("I2S initialized successfully.\n");
    }
    else
    {
        printf("I2S initialization failed.\n");
    }
    if (HAL_I2S_Transmit_DMA(&hi2s1, (uint16_t *)wavInfo.dataPtr, wavInfo.dataSize / 2) != HAL_OK)
    {
        printf("DMA transmit error, ErrorCode: %lu\n", hi2s1.ErrorCode);
        Error_Handler_2();
    }
}

#define OCTAVE_THRESHOLD_ANGLE 12 // Change this to adjust sensitivity
#define OCTAVE_THRESHOLD_ACCEL .4 // Adjust based on real-world testing
#define DRIFT_CORRECTIONZ 0.00001 // Small drift correction
#define DRIFT_CORRECTIONX 0.0001  // Small drift correction
#define DRIFT_CORRECTIONY 0.00001 // Small drift correction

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
            if (currentOctave < 7) // Prevent going above 7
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
            if (currentOctave > 1) // Prevent going below 1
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
// #endif // OCTAVE_TEST

int main(void)
{
    BOARD_Init();
    ADC_Init();
    TIMER_Init();

#ifdef I2S
    Play_Music(beep_stereo_wav_494, beep_stereo_wav_len_494);  //B4
    // Play_Music(beep_stereo_wav_466, beep_stereo_wav_len_466);  //A4/B4
    // Play_Music(beep_stereo_wav_440, beep_stereo_wav_len_440);  //A4
    // Play_Music(beep_stereo_wav_415, beep_stereo_wav_len_415);  //G4/A4
    // Play_Music(beep_stereo_wav_391, beep_stereo_wav_len_391);  //G4
    // Play_Music(beep_stereo_wav_370, beep_stereo_wav_len_370);  //F4/G4
    // Play_Music(beep_stereo_wav_349, beep_stereo_wav_len_349);  //F4
    // Play_Music(beep_stereo_wav_330, beep_stereo_wav_len_330);  //E4
    // Play_Music(beep_stereo_wav_311, beep_stereo_wav_len_311);  //D4/E4
    // Play_Music(beep_stereo_wav_293, beep_stereo_wav_len_293);  //D4
    // Play_Music(beep_stereo_wav_277, beep_stereo_wav_len_277);  //C4/D4
    // Play_Music(beep_stereo_wav_261, beep_stereo_wav_len_261);  //C4

    BNO055_Init();
    while (1)
    {
        // Read gyroscope values
        float rawX = (BNO055_ReadGyroX() - 18.19) / 2.98;
        float rawY = (BNO055_ReadGyroY()) / 2.98;
        float rawZ = (BNO055_ReadGyroZ() - 9.52) / 8.4;
        // printf("X: %0.1f, Y: %0.1f, Z: %0.1f\n", rawX, rawY, rawZ);

        float filteredZ = trapezoidal_average(gyroZ_samples, rawZ) - DRIFT_CORRECTIONZ * (HAL_GetTick());
        angleZ += ((filteredZ + prevZ) * 0.5 * DT);
        prevZ = filteredZ;

        // Read accelerometer values
        float Scaled_X = (float)BNO055_ReadAccelX() / 900.0;

        // Call the function to check for octave changes
        updateOctave(300 * angleZ, Scaled_X);
        // HAL_Delay(100); // Adjust delay to prevent excessive octave changes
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
