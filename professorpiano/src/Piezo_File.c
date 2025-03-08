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

// HJappy Birthday Notes
// GAGCBGGAGDCGGGECCBAFFECDC

// INCLUDES ***************************************************************************************
#include <stdio.h>
#include <stdlib.h>
#include <Piezo_File.h>

// DEFINE TESTS ***********************************************************************************
#define HAPPY_BIRTHDAY_STATES
#define HAPPY_BIRTHDAY_FUNCTION

// DEFINES ****************************************************************************************
// #define Index_WhiteKey 100
// #define Index_BlackKey 60

#define PEAK_WINDOW 10
// GLOBAL VARIABLES ***** **************************************************************************
volatile uint16_t adcBuffer[PEAK_WINDOW] = {0}; // Circular buffer for peak detection
volatile uint16_t adcBufferIndex = 0;           // Index for circular buffer
volatile uint16_t PiezoPeak = 0;                // Current peak value for peak detection or moving average
// TYPEDEFS ***************************************************************************************

// LOOKUP TABLES **********************************************************************************
const Note_t NOTE_MAP[5][2] =
    {
        /* WHITE_KEY  BLACK_KEY      FINGER */
        {Note_C, Note_Cs}, /* Thumb */
        {Note_D, Note_Ds}, /* Index */
        {Note_E, Note_F},  /* Middle */
        {Note_Fs, Note_G}, /* Ring */
        {Note_Gs, Note_A}  /* Pinky */
};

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

/*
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
    "A#"
};
*/

// ************************************************************************************************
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
    if (PiezoPeak > Index_WhiteKey)
    {
        printf("White Key Pressed (Peak: %d)\n", PiezoPeak);
        PiezoPeak = 0;
        return 1;
    }
    else if ((PiezoPeak > Index_BlackKey) && (PiezoPeak < Index_WhiteKey))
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

Finger_t GetFingerFromADC(uint16_t adcPin)
{
    switch (adcPin)
    {
    case PIEZO_R_THUMB_PIN:
        return Thumb;
    case PIEZO_R_INDEX_PIN:
        return Index;
    case PIEZO_R_MIDDLE_PIN:
        return Middle;
    case PIEZO_R_RING_PIN:
        return Ring;
    case PIEZO_R_PINKY_PIN:
        return Pinky;
    default:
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
