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

int Happy_Birthday()
{
    const int Song_Length = sizeof(HAPPY_BIRTHDAY) / sizeof(HAPPY_BIRTHDAY[0]);
    int current_note_index = 0;

    while (current_note_index < Song_Length)
    {
        const char *expected_note = HAPPY_BIRTHDAY[current_note_index];
        printf("Play the next note: %s\n", expected_note);

        // Wait for the correct note to be played
        int correct_note_played = 0;
        while (!correct_note_played)
        {
            // Read all fingers
            uint16_t Piezo_Read_Index[5] =
                {
                    ADC_Read(PIEZO_R_THUMB_PIN),
                    ADC_Read(PIEZO_R_INDEX_PIN),
                    ADC_Read(PIEZO_R_MIDDLE_PIN),
                    ADC_Read(PIEZO_R_RING_PIN),
                    ADC_Read(PIEZO_R_PINKY_PIN)};

            // Process all fingers
            for (int i = 0; i < 5; i++)
            {
                uint16_t peak = PiezoMovingPeakDetector(Piezo_Read_Index[i], (Finger_t)i);
                if (peak > 0)
                {
                    // Check if the played note matches the expected note
                    KeyType_t keyType = WhiteOrBlackKey(peak, (Finger_t)i);
                    if ((keyType == 0) || (keyType == 1))
                    {
                        Note_t played_note = NOTE_MAP[i][keyType];
                        if (played_note == expected_note)
                        {
                            correct_note_played = 1;
                            break;
                        }
                        else
                        {
                            printf("Wrong note! You played: %s, expected: %s\n", played_note, expected_note);
                        }
                    }
                }
            }
        }
        current_note_index++;
    }
    printf("Congratulations! You played the entire song!\n");
    return 0;
}