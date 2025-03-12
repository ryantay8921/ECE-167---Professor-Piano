/*
 * *  File: Piezo_File.c
 @a   Author: Cole Schreiner
 @f   Date Created: 3/6/2025
 @d   Description:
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
#include <math.h>
// #include <NoteFrequencies.h>

// DEFINE TESTS ***********************************************************************************
// #define EXCLUDE_MAIN
#define PIEZO
// #define PIEZO_CALIBRATE
// #define PIEZO_TELEPLOT
#define PIEZO_FREEPLAY

// #define STATE_MACHINE

// #define HAPPY_BIRTHDAY_SONG
// #define SONG_TEST_SONG

// DEFINES ****************************************************************************************
#define PRINT_FLAG 0
#define SLOW_PRINTING 100

#ifndef PIEZO_CALIBRATE
#define Calibrate_Thumb_BlackKey 58
#define Calibrate_Thumb_WhiteKey 100

#define Calibrate_Index_BlackKey 65
#define Calibrate_Index_WhiteKey 150

#define Calibrate_Middle_BlackKey 72
#define Calibrate_Middle_WhiteKey 300

#define Calibrate_Ring_BlackKey 70
#define Calibrate_Ring_WhiteKey 170

#define Calibrate_Pinky_BlackKey 55
#define Calibrate_Pinky_WhiteKey 100
#endif // PIEZO_CALIBRATE

#define NOISE_THRESHOLD 30

// PINOUTS ****************************************************************************************

#define PIEZO_R_THUMB_PIN ADC_0  // Pin 36 - Piezo Sensor (ADC_0)
#define PIEZO_R_INDEX_PIN ADC_1  // Pin 37 - Piezo Sensor (ADC_1)
#define PIEZO_R_MIDDLE_PIN ADC_2 // Pin 38 - Piezo Sensor (ADC_2)
#define PIEZO_R_RING_PIN ADC_3   // Pin 39 - Piezo Sensor (ADC_3)
#define PIEZO_R_PINKY_PIN ADC_4  // Pin 40 - Piezo Sensor (ADC_4)

// LEDS (on board LEDs for now)
#define LED_THUMB_PIN   0b00000001
#define LED_INDEX_PIN   0b00000010
#define LED_MIDDLE_PIN  0b00000100
#define LED_RING_PIN    0b00001000
#define LED_PINKY_PIN   0b00010000
#define LED_ALL_PINS    0b11111111
#define LED_OFF_PINS    0b00000000
// GLOBAL VARIABLES *******************************************************************************

// TYPEDEFS ***************************************************************************************
typedef enum
{
    Unknown = 0,
    Thumb = 1,
    Index = 2,
    Middle = 3,
    Ring = 4,
    Pinky = 5
} Finger_t;


typedef enum
{
    INVALID_KEY = -1,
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
extern const char *SONG_TEST[];
extern const char *SONG_TEST2[];
extern const char *GetNoteString(Note_t note);
extern const uint8_t FINGER_PIN[6];
extern const uint8_t LED_PIN[6];
// FUNCTION PROTOTYPES ****************************************************************************
/**
 * @brief Measures key press thresholds for a given finger.
 * @param finger The finger being used.
 * @param blackKeyThreshold Pointer to store the black key threshold.
 * @param whiteKeyThreshold Pointer to store the white key threshold.
 */
void MeasureKeyPressThresholds(Finger_t finger, uint16_t *blackKeyThreshold, uint16_t *whiteKeyThreshold);

/**
 * @brief Sets the LEDs to indicate the played note.
 */
void SET_LEDS(const char *note);

/**
 * @brief Initializes the Piezo sensor, setting baselines and thresholds for each finger.
 */
void Piezo_Init(void);

/**
 * @brief Detects peaks in Piezo readings and determines key presses.
 * @param Piezo_Read The current Piezo sensor reading.
 * @param finger The finger being used for pressing.
 * @param currentTime The current system time.
 * @return The detected peak value or 0 if no valid peak is found.
 */
uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read, Finger_t finger, uint32_t currentTime);

/**
 * @brief Determines whether a pressed key is a white or black key.
 * @param PiezoPeak The detected peak value.
 * @param finger The finger being used for pressing.
 * @return 1 if a white key is pressed, 0 for a black key, and -1 if no key is detected.
 */
int WhiteOrBlackKey(int PiezoPeak, Finger_t finger);

/**
 * @brief Guides the user in playing Happy Birthday by detecting correct notes.
 * @return 1 if the song is completed, 0 if still in progress.
 */
int Happy_Birthday(void);


// ************************************************************************************************