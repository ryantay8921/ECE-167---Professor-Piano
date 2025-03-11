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
#include "Board.h"

// DEFINE TESTS ***********************************************************************************
#define HAPPY_BIRTHDAY_STATES
#define HAPPY_BIRTHDAY_FUNCTION

// DEFINES ****************************************************************************************
// #define Index_WhiteKey 100
// #define Index_BlackKey 60

#define PEAK_WINDOW 10
#define PRIORITY_TIME_WINDOW 150
// GLOBAL VARIABLES ***** **************************************************************************
// volatile uint16_t adcBuffer[PEAK_WINDOW] = {0}; // Circular buffer for peak detection
// volatile uint16_t adcBufferIndex = 0;           // Index for circular buffer
volatile uint16_t PiezoPeak = 0;                                                                 // Current peak value for peak detection or moving average
static uint32_t lastPressTime[5] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX}; // Last press time for each finger
// TYPEDEFS ***************************************************************************************

// LOOKUP TABLES **********************************************************************************
const Note_t NOTE_MAP[5][2] =
    {
        /* WHITE_KEY  BLACK_KEY      FINGER */
        {Note_C, Note_Cs}, /* Thumb */
        {Note_D, Note_Ds}, /* Index */
        {Note_E, Note_E},  /* Middle */
        {Note_F, Note_Fs}, /* Ring */
        {Note_G, Note_Gs}, /* Pinky */
};

const char *HAPPY_BIRTHDAY[] =
    {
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

const char *SONG_TEST[] =
    {
        "C",
        "D",
        "E",
        "F",
        "G",
        "C#",
        "D#",
        "F#",
        "G#"};

const char *GetNoteString(Note_t note)
{
    switch (note)
    {
    case Note_C:
        return "C";
    case Note_Cs:
        return "C#";
    case Note_D:
        return "D";
    case Note_Ds:
        return "D#";
    case Note_E:
        return "E";
    case Note_F:
        return "F";
    case Note_Fs:
        return "F#";
    case Note_G:
        return "G";
    case Note_Gs:
        return "G#";
    case Note_A:
        return "A";
    case Note_As:
        return "A#";
    case Note_B:
        return "B";
    default:
        return "Unknown";
    }
};

// ************************************************************************************************
#ifndef PIEZO
int Check_BiologicalError(uint32_t currentTime)
{
    // Check if the ring finger and pinky were pressed within the time window
    if (lastPressTime[Ring] != UINT32_MAX && lastPressTime[Pinky] != UINT32_MAX && // Ensure timestamps are initialized
        (currentTime - lastPressTime[Ring]) <= PRIORITY_TIME_WINDOW &&
        (currentTime - lastPressTime[Pinky]) <= PRIORITY_TIME_WINDOW)
    {
        return 1; // Prioritize pinky
    }
    return 0; // No prioritization needed
}

uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read, Finger_t finger, uint32_t currentTime)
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

        // Update last press time for this finger
        lastPressTime[finger] = currentTime;

        // Check if I need to ignore the ring finger
        if (Check_BiologicalError(currentTime) && (finger == Ring))
        {
            // // Ignore the ring finger
            // if (PRINT_FLAG)
            // {
            //     printf("Ignoring Ring Finger due to biological error\n");
            // }
            return 0;
        }

        // Process the peak right away
        KeyType_t keyType = WhiteOrBlackKey(finalPeak, finger);
        if ((keyType == 0) || (keyType == 1))
        {
            const char *note = GetNoteString(NOTE_MAP[finger][keyType]);
            if (PRINT_FLAG)
            {
                printf("%s Key Pressed on %d finger (Peak: %d, Note: %s)\n",
                       keyType == WHITE_KEY ? "White" : "Black",
                       finger, finalPeak, note);
            }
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

#ifndef PIEZO_FREEPLAY
int Happy_Birthday()
{
#ifdef HAPPY_BIRTHDAY_SONG
    const int Song_Length = sizeof(HAPPY_BIRTHDAY) / sizeof(HAPPY_BIRTHDAY[0]);
#endif // HAPPY_BIRTHDAY_SONG
#ifdef SONG_TEST_SONG
    const int Song_Length = sizeof(SONG_TEST) / sizeof(SONG_TEST[0]);
#endif // SONG_TEST_SONG
    int current_note_index = 0;

    while (current_note_index < Song_Length)
    {
#ifdef HAPPY_BIRTHDAY_SONG
        const char *expected_note = HAPPY_BIRTHDAY[current_note_index];
#endif // HAPPY_BIRTHDAY_SONG
#ifdef SONG_TEST_SONG
        const char *expected_note = SONG_TEST[current_note_index];
#endif // SONG_TEST_SONG
        printf("Play the next note: %s\n", expected_note);

        // Wait for the correct note to be played
        int correct_note_played = 0;
        while (!correct_note_played)
        {
            uint32_t currentTime = TIMERS_GetMilliSeconds();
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
                uint16_t peak = PiezoMovingPeakDetector(Piezo_Read_Index[i], (Finger_t)i, currentTime);
                if (peak > 0)
                {
                    // Check if the played note matches the expected note
                    KeyType_t keyType = WhiteOrBlackKey(peak, (Finger_t)i);
                    if ((keyType == 0) || (keyType == 1))
                    {
                        const char *played_note = GetNoteString(NOTE_MAP[i][keyType]);
                        if (strcmp(played_note, expected_note) == 0)
                        {
                            correct_note_played = 1;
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
#endif // PIEZO_FREEPLAY

#ifdef EXCLUDE_MAIN
int main(void)
{
    BOARD_Init();
    ADC_Init();
    TIMER_Init();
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

#ifndef PIEZO_FREEPLAY
        Happy_Birthday();
#endif // PIEZO_FREEPLAY

        // HAL_Delay(20);
        // i++;
    }
#endif // PIEZO
}
#endif // EXCLUDE_MAIN
#endif

/*
int main(void)
{
    BOARD_Init();
    LEDS_Init();

    uint8_t buttons = 0;
    while (1)
    {
        buttons = buttons_state();
        printf("%d %d %d %d\r\n", (buttons >> 3) & 0x1, (buttons >> 2) & 0x1, (buttons >> 1) & 0x1, buttons & 0x1);
    }

    for (uint8_t i = 0; i < 256; i++)
    {
        set_leds(i);
        HAL_Delay(200);
    }
    while (TRUE)
        ;
}
 */