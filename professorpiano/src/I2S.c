#include "I2S.h"

I2S_HandleTypeDef hi2s1;  // I2S handle


// I2S Initialization
void I2S_Init(void) {
    // Enable the I2S clock
    __HAL_RCC_SPI2_CLK_ENABLE();

    // Configure I2S
    hi2s1.Instance = SPI2;
    hi2s1.Init.Mode = I2S_MODE_MASTER_TX;
    hi2s1.Init.Standard = I2S_STANDARD_PHILIPS;
    hi2s1.Init.DataFormat = I2S_DATAFORMAT_16B;
    hi2s1.Init.MCLKOutput = I2S_MCLKOUTPUT_DISABLE; // Enable MCLK (optional)
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_48K;
    hi2s1.Init.CPOL = I2S_CPOL_LOW;
    hi2s1.Init.ClockSource = I2S_CLOCK_PLL;
    hi2s1.Init.FullDuplexMode = I2S_FULLDUPLEXMODE_DISABLE;

    if (HAL_I2S_Init(&hi2s1) != HAL_OK) {
        Error_Handler_2();
    }
}
// I2S MSP Initialization (GPIO and clock setup)
DMA_HandleTypeDef hdma_spi2_tx;

void HAL_I2S_MspInit(I2S_HandleTypeDef* hi2s) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (hi2s->Instance == SPI2) {
        // Enable GPIO clocks
        __HAL_RCC_SPI2_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();
        __HAL_RCC_GPIOC_CLK_ENABLE();  // For MCLK (optional)
        __HAL_RCC_DMA1_CLK_ENABLE();    // Enable DMA clock

        // Configure I2S pins: PB12 (WS), PB13 (SCK), PB15 (SD)
        GPIO_InitStruct.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_15;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

        // Configure PC6 for I2S2 MCLK (if used)
        // GPIO_InitStruct.Pin = GPIO_PIN_6;
        // GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        // GPIO_InitStruct.Pull = GPIO_NOPULL;
        // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        // GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
        // HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);


        /**I2S2 GPIO Configuration    
        PC3     ------> I2S2_SD
        PB12     ------> I2S2_WS
        PB13     ------> I2S2_CK
        PC6     ------> I2S2_MCK 
        */
        // GPIO_InitStruct.Pin = GPIO_PIN_3|GPIO_PIN_6;
        // GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        // GPIO_InitStruct.Pull = GPIO_NOPULL;
        // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        // GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
        // HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

        // GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
        // GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        // GPIO_InitStruct.Pull = GPIO_NOPULL;
        // GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        // GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
        // HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

        // Configure DMA for SPI2_TX
        hdma_spi2_tx.Instance = DMA1_Stream4;  // Adjust stream as necessary
        hdma_spi2_tx.Init.Channel = DMA_CHANNEL_0;  // Adjust channel as necessary
        hdma_spi2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
        hdma_spi2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
        hdma_spi2_tx.Init.MemInc = DMA_MINC_ENABLE;
        hdma_spi2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
        hdma_spi2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
        hdma_spi2_tx.Init.Mode = DMA_CIRCULAR;  // Circular mode for continuous transmission
        // hdma_spi2_tx.Init.Mode = DMA_NORMAL;  // Normal mode for 1 transmission
        hdma_spi2_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
        hdma_spi2_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
        
        if (HAL_DMA_Init(&hdma_spi2_tx) != HAL_OK)
        {
            Error_Handler_2();
        }

        // Link DMA handle to I2S handle
        __HAL_LINKDMA(hi2s, hdmatx, hdma_spi2_tx);
    }
}


void Error_Handler_2(void)
{
    __disable_irq();
    static int halfBlinkPeriod = 500000;
    static int timer = 0;
    while (1)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        while (timer < halfBlinkPeriod)
        {
            timer++;
        }
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        timer = 0;
        while (timer < halfBlinkPeriod)
        {
            timer++;
        }
        timer = 0;
    }
}