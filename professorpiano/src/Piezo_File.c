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
uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read, Finger_t finger)
{
    /*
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
    */
    // Use arrays to track state for each finger
    static uint16_t lastAdcValue[5] = {0};
    static uint16_t maxPeak[5] = {0};
    static uint8_t isRising[5] = {0};

    if (Piezo_Read > lastAdcValue[finger])
    {
        // Signal is rising, update the peak
        maxPeak[finger] = Piezo_Read;
        isRising[finger] = 1;
    }
    else if (isRising[finger] && Piezo_Read < lastAdcValue[finger])
    {
        // Signal started dropping, finalize the peak
        uint16_t finalPeak = maxPeak[finger];
        maxPeak[finger] = 0;
        isRising[finger] = 0;
        lastAdcValue[finger] = Piezo_Read;

        // Process the peak right away
        KeyType_t keyType = WhiteOrBlackKey(finalPeak, finger);
        if ((keyType == 0) || (keyType == 1))
        { // -1 could indicate "no valid press"
            Note_t note = NOTE_MAP[finger][keyType];
            printf("%s Key Pressed on %d finger (Peak: %d, Note: %d)\n",
                   keyType == WHITE_KEY ? "White" : "Black",
                   finger, finalPeak, note);

            // Additional processing or return a struct with all info
        }

        return finalPeak;
    }

    lastAdcValue[finger] = Piezo_Read;
    return 0;
}

int WhiteOrBlackKey(int PiezoPeak, Finger_t finger)
{
    if (PiezoPeak > Index_WhiteKey)
    {
        // printf("White Key Pressed (Peak: %d)\n", PiezoPeak);
        // PiezoPeak = 0;
        return WHITE_KEY;
    }
    else if ((PiezoPeak > Index_BlackKey) && (PiezoPeak < Index_WhiteKey))
    {
        // printf("Black Key Pressed (Peak: %d)\n", PiezoPeak);
        // PiezoPeak = 0;
        return BLACK_KEY;
    }
    // else Piezo reading is too small or was untapped
    else
    {
        PiezoPeak = 0;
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
