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

// DEFINE TESTS ***********************************************************************************
// #define HAPPY_BIRTHDAY_STATES
// #define HAPPY_BIRTHDAY_FUNCTION

// DEFINES ****************************************************************************************
#define WhiteKey 90
#define BlackKey 40

// PINOUTS ****************************************************************************************
#define PIEZO_R_INDEX_PIN ADC_1 // Pin 37 - Piezo Sensor (ADC_1)
#define PEIZO_R_MIDDLE_PIN ADC_2 // Pin 38 - Piezo Sensor (ADC_2)
#define PEIZO_R_RING_PIN ADC_3 // Pin 39 - Piezo Sensor (ADC_3)
#define PEIZO_R_PINKY_PIN ADC_4 // Pin 40 - Piezo Sensor (ADC_4)
#define PEIZO_R_THUMB_PIN ADC_5 // Pin 41 - Piezo Sensor (ADC_5)
// GLOBAL VARIABLES *******************************************************************************

// TYPEDEFS ***************************************************************************************

// LOOKUP TABLES **********************************************************************************
extern const char* HAPPY_BIRTHDAY[];

// FUNCTION PROTOTYPES ****************************************************************************
uint16_t PiezoMovingPeakDetector(uint16_t Piezo_Read);
int WhiteOrBlackKey(int PiezoPeak);
int GetNoteFromFinger(int Finger, int SharpFlat);
int Happy_Birthday();

// ************************************************************************************************