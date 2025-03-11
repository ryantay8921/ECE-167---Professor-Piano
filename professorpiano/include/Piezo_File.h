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
#include <string.h>
#include <timers.h>
#include <leds.h>

// DEFINE TESTS ***********************************************************************************
<<<<<<< HEAD
//#define PIEZO
// #define PIEZO_TELEPLOT
//#define PIEZO_FREEPLAY
// #define HAPPY_BIRTHDAY

#define PRINT_FLAG 1
=======
#define EXCLUDE_MAIN
#define PIEZO
// #define PIEZO_TELEPLOT
// #define PIEZO_FREEPLAY
// #define HAPPY_BIRTHDAY_SONG
#define SONG_TEST_SONG
>>>>>>> refs/remotes/origin/master

// DEFINES ****************************************************************************************
#define PRINT_FLAG 1

#define Index_WhiteKey 60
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

// LEDS (on board LEDs for now)
#define LED_THUMB_PIN   00000001
#define LED_INDEX_PIN   00000010
#define LED_MIDDLE_PIN  00000100
#define LED_RING_PIN    00001000
#define LED_PINKY_PIN   00010000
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
extern const Note_t NOTE_MAP[5][2];
extern const char *HAPPY_BIRTHDAY[];
// extern const char *SONG_TEST[];
// FUNCTION PROTOTYPES ****************************************************************************

/* 
    Author: Cole Schreiner
    Function: PiezoMovingPeakDetector
    Description: 
        This function will take in the Piezo reading and the finger that is being pressed.
        It will then determine if the finger is pressing a white or black key.
        If the finger is not pressing a key, it will return 0.
*/
uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read, Finger_t finger, uint32_t currentTime);

/* 
    Author: Cole Schreiner
    Function: WhiteOrBlackKey
    Description: 
        This function will take in the Piezo reading and the finger that is being pressed.
        It will then determine if the finger is pressing a white or black key.
        If the finger is not pressing a key, it will return -1.
*/
int WhiteOrBlackKey(int PiezoPeak, Finger_t finger);

/* 
    Author: Cole Schreiner
    Function: Happy_Birthday
    Description: 
        This function will teach the user how to play Happy Birthday.
        It will say what note to play and what finger to use.
        It will then wait for the user to play the note.
        If the user plays the correct note, it will move to the next note.
        If the user plays the wrong note, it will say "Try again" and wait to move on.
*/
int Happy_Birthday();

/* 
    Author: Cole Schreiner
    Function: Check_BiologicalError
    Description: 
        This function will check if the ring finger and pinky were pressed within the time window.
        If they were, it will prioritize the pinky.
        This is because most humans (including myself) are unable to curl their pinky without also curling their ring finger.
        This function will help ignore the ring finger when the pinky is pressed.
        Prioritize Pinky
        ***** Might be unnecessary and i can just fix with hardware *****
*/
int Check_BiologicalError(uint32_t currentTime);

// ************************************************************************************************