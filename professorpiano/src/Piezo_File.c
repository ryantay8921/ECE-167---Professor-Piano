/*
 *   File: Piezo_File.c
 *   Author: Cole Schreiner
 *   Date Created: 3/6/2025
 *   Description:
 *      State Machine for the Piezo sensor.
 *      It will switch between states depending on if the correct note is being played for given a song.
 *      Correct note is determined by the state machine expecting a specific finger to play white or black keys.
 *      For the right hand, it starts in Middle c (unless BNO055 is used to change the octave).
 *      Fingers are as follows:
 *           Thumb = C
 *           Index = D
 *           Middle = E
 *           Ring = F
 *           Pinky = G
 *      Sharp/Flat notes for right hand:
 *           Thumb = C#
 *           Index = D#
 *           Middle = F#
 *           Ring = G#
 *           Pinky = A#
 */
/*
Alternatively, I might just use a function for the song instead of a state machine.
 */

// INCLUDES ***************************************************************************************
#include <stdio.h>
#include <stdlib.h>
#include <Piezo_File.h>

// DEFINE TESTS ***********************************************************************************
#define HAPPY_BIRTHDAY_STATES
#define HAPPY_BIRTHDAY_FUNCTION

// DEFINES ****************************************************************************************
// #define WhiteKey 100
// #define BlackKey 60

#define PEAK_WINDOW 10
// GLOBAL VARIABLES ***** **************************************************************************
volatile uint16_t adcBuffer[PEAK_WINDOW] = {0};  // Circular buffer for peak detection
volatile uint16_t adcBufferIndex = 0;            // Index for circular buffer
volatile uint16_t PiezoPeak = 0;                 // Current peak value for peak detection or moving average
// TYPEDEFS ***************************************************************************************

// LOOKUP TABLES **********************************************************************************
const char *HAPPY_BIRTHDAY[] = {
    "G",
    "A",
    "G",
    "C",
    "B",
    "G",
    "G",
    "A",
    "G",
    "D",
    "C",
    "G",
    "G",
    "E",
    "C",
    "C",
    "B",
    "A",
    "F",
    "F",
    "E",
    "C",
    "D",
    "C"};

const char *Fingers[] = {
    "Thumb",
    "Index",
    "Middle",
    "Ring",
    "Pinky"};

const char *PianoKeys[] = {
    "C",
    "D",
    "E",
    "F",
    "G",
    "A",
    "B",
    "C#",
    "D#",
    "F#",
    "G#",
    "A#"};
// ************************************************************************************************

#ifdef HAPPY_BIRTHDAY_STATES
// GAGCBGGAGDCGGGECCBAFFECDC
#endif // HAPPY_BIRTHDAY_STATES

// uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read)
// {
//     // Add the new sample to the buffer
//     adcBuffer[adcBufferIndex] = Piezo_Read;

//     // Update the buffer index (circular buffer)
//     adcBufferIndex = (adcBufferIndex + 1) % PEAK_WINDOW;

//     // Find the new peak in the buffer
//     PiezoPeak = 0;
//     for (int i = 0; i < PEAK_WINDOW; i++)
//     {
//         if (adcBuffer[i] > PiezoPeak)
//         {
//             PiezoPeak = adcBuffer[i];
//         }
//     }

//     return PiezoPeak;
// }

uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read)
{
    static uint16_t lastAdcValue = 0; // Track the last ADC value
    static uint16_t maxPeak = 0;      // Store the detected peak
    static uint8_t isRising = 0;      // Track if the signal is rising

    if (Piezo_Read > lastAdcValue)
    {
        // Signal is rising, update the peak
        maxPeak = Piezo_Read;
        isRising = 1;
    }
    else if (isRising && Piezo_Read < lastAdcValue)
    {
        // Signal started dropping, finalize the peak
        PiezoPeak = maxPeak;
        maxPeak = 0;
        isRising = 0;
        WhiteOrBlackKey(PiezoPeak);
        return PiezoPeak;
    }

    lastAdcValue = Piezo_Read;
    return 0; // Return 0 if not a valid peak yet
}

int WhiteOrBlackKey(int PiezoPeak)
{
    if (PiezoPeak > WhiteKey)
    {
        printf("White Key Pressed (Peak: %d)\n", PiezoPeak);
        PiezoPeak = 0;
        return 1;
    }
    else if ((PiezoPeak > BlackKey) && (PiezoPeak < WhiteKey))
    {
        printf("Black Key Pressed (Peak: %d)\n", PiezoPeak);
        PiezoPeak = 0;
        return 0;
    }
    // else Piezo reading is too small or was untapped
    else
    {
        PiezoPeak = 0;
        return -1;
    }
}

int GetNoteFromFinger(int Finger, int SharpFlat)
{
    // Right Hand
    if (Finger == 0)
    {
        return 0 + SharpFlat;
    }
    else if (Finger == 1)
    {
        return 2 + SharpFlat;
    }
    else if (Finger == 2)
    {
        return 4 + SharpFlat;
    }
    else if (Finger == 3)
    {
        return 5 + SharpFlat;
    }
    else if (Finger == 4)
    {
        return 7 + SharpFlat;
    }
    else
    {
        return -1;
    }
}

const int Song_Length = sizeof(HAPPY_BIRTHDAY) / sizeof(HAPPY_BIRTHDAY[0]);
int Happy_Birthday()
{
    for (int i = 0; i < Song_Length; i++)
    {
        printf("%s\n", HAPPY_BIRTHDAY[i]);
    }
    return 0;
}
