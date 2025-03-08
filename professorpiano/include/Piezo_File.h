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
#include <ADC.h>

// DEFINE TESTS ***********************************************************************************
// #define HAPPY_BIRTHDAY_STATES
// #define HAPPY_BIRTHDAY_FUNCTION

// DEFINES ****************************************************************************************
#define Index_WhiteKey 80
#define Index_BlackKey 30

#define Middle_WhiteKey 120
#define Middle_BlackKey 30

#define Ring_WhiteKey 100
#define Ring_BlackKey 30

#define Pinky_WhiteKey 100
#define Pinky_BlackKey 25

#define Thumb_WhiteKey 60
#define Thumb_BlackKey 25

// PINOUTS ****************************************************************************************
#define PIEZO_R_THUMB_PIN ADC_0  // Pin 36 - Piezo Sensor (ADC_0)
#define PIEZO_R_INDEX_PIN ADC_1  // Pin 37 - Piezo Sensor (ADC_1)
#define PIEZO_R_MIDDLE_PIN ADC_2 // Pin 38 - Piezo Sensor (ADC_2)
#define PIEZO_R_RING_PIN ADC_3   // Pin 39 - Piezo Sensor (ADC_3)
#define PIEZO_R_PINKY_PIN ADC_4  // Pin 40 - Piezo Sensor (ADC_4)
// GLOBAL VARIABLES *******************************************************************************

// TYPEDEFS ***************************************************************************************
typedef enum
{
    Thumb = 0,
    Index = 1,
    Middle = 2,
    Ring = 3,
    Pinky = 4
} Finger_t;

typedef enum
{
    BLACK_KEY = 1,
    WHITE_KEY = 0
} KeyType_t;

typedef enum
{
    Note_C = 1,
    Note_Cs = 2,
    Note_D = 3,
    Note_Ds = 4,
    Note_E = 5,
    Note_F = 6,
    Note_Fs = 7,
    Note_G = 8,
    Note_Gs = 9,
    Note_A = 10,
    Note_As = 11,
    Note_B = 12
} Note_t;

// LOOKUP TABLES **********************************************************************************
extern const char *HAPPY_BIRTHDAY[];
extern const Note_t NOTE_MAP[5][2];
// FUNCTION PROTOTYPES ****************************************************************************
uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read, Finger_t finger);
int WhiteOrBlackKey(int PiezoPeak, Finger_t finger);
Finger_t WhatFinger(uint16_t adcPin);

int GetNoteFromFinger(int Finger, int SharpFlat);
int Happy_Birthday();

// ************************************************************************************************