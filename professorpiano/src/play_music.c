#include "play_music.h"
#include "../../beep_stereo/beep_stereo_array.h"


void Music_Init(void){
        I2S_Init();
        WavInfo wavInfo;
        int err = parseWav(beep_stereo_wav, beep_stereo_wav_len, &wavInfo);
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