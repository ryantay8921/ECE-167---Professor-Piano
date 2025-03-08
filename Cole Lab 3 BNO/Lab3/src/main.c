// Cole Schreiner
// Lab 3
// Due 2/14/2025

// INCLUDES ******************************************************
#include <stdio.h>
#include <stdlib.h>
#include <Board.h>
#include <BNO055.h>
#include <I2C.h>
#include <math.h>
#include <timers.h>
#include <ADC.h>
// #include <pwm.h>
// #include <buttons.h>
// #include <leds.h>
// PINOUTS *******************************************************
// BNO055 -> STM32
// Vin -> 3V3   (Pin 60)
// 3vo
// GND -> GND   (Pin 63)
// SDA -> SDA   (Pin 62)
// SCL -> SCL   (Pin 61)
// RST
// TESTS *********************************************************
// #define PART2_Accel
// #define PART2_Mag
// #define PART3_Gyro_Moving_Average
#define PART3_Gyro_Angles
// ***************************************************************
#define BUFFER_SIZE 20  // Size of the moving average buffer
#define SAMPLE_RATE 50  // Sample rate in Hz (50Hz for BNO055)
#define GYRO_SCALE 600.0f  // Gyroscope scale in degrees
#define GYRO_DRIFT_X 0.000156f  // Gyroscope bias drift in degrees per ms as calculated from matlab
#define GYRO_DRIFT_Y 0.000238f  // Gyroscope bias drift in degrees per ms as calculated from matlab
#define GYRO_DRIFT_Z 0.000065f  // Gyroscope bias drift in degrees per ms as calculated from matlab
// MAGNETOMETER ********************************************************
#define MAG_EXPECTED_HORIZONTAL 23194.9f // Expected horizontal magnetic field in nT
#define MAG_EXPECTED_VERTICAL 41003.0f // Expected vertical magnetic field in nT
#define MAG_X_NORTH -360.0f    // X front edge of sensor facing North
#define MAG_X_SOUTH -1300.0f     // X back side facing North
#define MAG_Y_NORTH -1350.0f    // Y front facing North (right edge) (no wires)
#define MAG_Y_SOUTH -440.0f     // Y back facing North  (left edge)  (with wires)
#define MAG_Z_UP -1200.0f       // Z up
#define MAG_Z_DOWN -630.0f      // Z down
// GYRO **************************************************************
// Global variables for moving average buffers
float GyroX_buffer[BUFFER_SIZE] = {0};
float GyroY_buffer[BUFFER_SIZE] = {0};
float GyroZ_buffer[BUFFER_SIZE] = {0};
int buffer_index = 0;

// Global variables for angle integration
float angleX = 0.0f, angleY = 0.0f, angleZ = 0.0f;

// Function to compute moving average
float moving_average(float *buffer, float new_value) {
    buffer[buffer_index] = new_value;
    float sum = 0.0f;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        sum += buffer[i];
    }
    buffer_index = (buffer_index + 1) % BUFFER_SIZE;
    return sum / BUFFER_SIZE;
}

int main(void)
{
    BOARD_Init();
    BNO055_Init();
    I2C_Init();
    TIMER_Init();

    // Accelerometer Variables
    float Accel_XMAX = 960.0f;
    float Accel_YMAX = 930.0f;
    float Accel_ZMAX = 980.0f;

    float Accel_XMIN = -1023.0f;
    float Accel_YMIN = -1062.0f;
    float Accel_ZMIN = -1030.0f;
    
    float Accel_BiasX = (Accel_XMAX + Accel_XMIN) / 2.0f;
    float Accel_BiasY = (Accel_YMAX + Accel_YMIN) / 2.0f;
    float Accel_BiasZ = (Accel_ZMAX + Accel_ZMIN) / 2.0f;
    
    float Accel_ScaledX = (Accel_XMAX - Accel_XMIN) / 2.0f;
    float Accel_ScaledY = (Accel_YMAX - Accel_YMIN) / 2.0f;
    float Accel_ScaledZ = (Accel_ZMAX - Accel_ZMIN) / 2.0f;

    float Accel_CalibratedX = 0.0f;
    float Accel_CalibratedY = 0.0f;
    float Accel_CalibratedZ = 0.0f;

    // Initialize gyroscope bias values
    float GyroX_bias = 6.49120f;
    float GyroY_bias = 15.11680f;
    float GyroZ_bias = 8.30080f;

    // Magnetometer Variables
    float MagBiasX = (MAG_X_NORTH + MAG_X_SOUTH) / 2.0f;
    float MagBiasY = (MAG_Y_NORTH + MAG_Y_SOUTH) / 2.0f;
    float MagBiasZ = (MAG_Z_UP + MAG_Z_DOWN) / 2.0f;

    float MagScaleX = (MAG_X_NORTH - MAG_X_SOUTH) / (2.0f * MAG_EXPECTED_HORIZONTAL);
    float MagScaleY = (MAG_Y_NORTH - MAG_Y_SOUTH) / (2.0f * MAG_EXPECTED_HORIZONTAL);
    float MagScaleZ = (MAG_Z_UP - MAG_Z_DOWN) / (2.0f * MAG_EXPECTED_VERTICAL);

    while (1)
    {

        char initResult = BNO055_Init();

        if (initResult != TRUE)
        {
            printf("Initialization of IMU failed, stopping here\r\n");
        }
        else
        {
            printf("Initialization succeeded\r\n");
            int i = 0;

            while (TRUE)
            {
                #ifdef PART2_Accel
                int rawAccelX = BNO055_ReadAccelX();
                int rawAccelY = BNO055_ReadAccelY();
                int rawAccelZ = BNO055_ReadAccelZ();

                Accel_CalibratedX = (rawAccelX - Accel_BiasX) / Accel_ScaledX;
                Accel_CalibratedY = (rawAccelY - Accel_BiasY) / Accel_ScaledY;
                Accel_CalibratedZ = (rawAccelZ - Accel_BiasZ) / Accel_ScaledZ;

                printf(">x:%d:%d \n", i, rawAccelX);
                printf(">Scaledx:%d:%0.2f \n", i, Accel_CalibratedX);
                
                printf(">y:%d:%d \n", i, rawAccelY);
                printf(">Scaledy:%d:%0.2f \n", i, Accel_CalibratedY);
                
                printf(">z:%d:%d \n", i, rawAccelZ);
                printf(">Scaledz:%d:%0.2f \n", i, Accel_CalibratedZ);
                #endif // PART2_Accel


                #ifdef PART2_Mag
                float MagX = BNO055_ReadMagX();
                float MagY = BNO055_ReadMagY();
                float MagZ = BNO055_ReadMagZ();

                float MagCalibratedX = (MagX - MagBiasX) / MagScaleX;
                float MagCalibratedY = (MagY - MagBiasY) / MagScaleY;
                float MagCalibratedZ = (MagZ - MagBiasZ) / MagScaleZ;
          
                printf(">x:%d:%0.2f \n", i, MagX);
                printf(">Calibratedx:%d:%0.2f \n", i, MagCalibratedX);
                
                printf(">y:%d:%0.2f \n", i, MagY);
                printf(">Calibratedy:%d:%0.2f \n", i, MagCalibratedY);
            
                printf(">z:%d:%0.2f \n", i, MagZ);
                printf(">Calibratedz:%d:%0.2f \n", i, MagCalibratedZ);
                #endif // PART2_Mag

                #ifdef PART3_Gyro_Moving_Average
                // Moving Average
                // int gyroX = BNO055_ReadGyroX();
                // int gyroY = BNO055_ReadGyroY();
                // int gyroZ = BNO055_ReadGyroZ();

                float gyroX_avg = 0.0f;
                float gyroY_avg = 0.0f;
                float gyroZ_avg = 0.0f;
                int counter = 0;
                int PlotRate = 40;

                for (int j = 0; j < PlotRate; j++)
                {
                    gyroX_avg += BNO055_ReadGyroX() + 6.49120;
                    gyroY_avg += BNO055_ReadGyroY() + 15.11680;
                    gyroZ_avg += BNO055_ReadGyroZ() - 8.30080;
                    HAL_Delay(10);
                    counter++;
                }
                
                if (counter <= PlotRate)
                {
                    gyroX_avg /= counter;
                    gyroY_avg /= counter;
                    gyroZ_avg /= counter;

                    printf(">x:%d:%0.2f \n", i, gyroX_avg);
                    printf(">y:%d:%0.2f \n", i, gyroY_avg);
                    printf(">z:%d:%0.2f \n", i, gyroZ_avg);

                    gyroX_avg = 0.0f;
                    gyroY_avg = 0.0f;
                    gyroZ_avg = 0.0f;
                    counter = 0;
                }
                
                // Part 3.2 Gyroscope Angle Integration
                float GyroAngleX = 0.0f;
                float GyroAngleY = 0.0f;
                float GyroAngleZ = 0.0f;
                
                float GyroX = 0.0f;
                float GyroY = 0.0f;
                float GyroZ = 0.0f;
                
                float GyroX_bias = 6.49120;
                float GyroY_bias = 15.11680;
                float GyroZ_bias = -8.30080;
                
                #endif // PART3_Gyro_Moving_Average

                #ifdef PART3_Gyro_Angles
                // Computed Gyro Bias Values:
                // Bias X: 6.49120
                // Bias Y: 15.11680
                // Bias Z: 8.30080
                // Gyro Bias Drift Over 12 Minutes:
                // Drift X: 56.2309 °/hour
                // Drift Y: 85.8060 °/hour
                // Drift Z: 23.4020 °/hour
                // Read raw gyroscope data
                int ReadGyroX = BNO055_ReadGyroX();
                int ReadGyroY = BNO055_ReadGyroY();
                int ReadGyroZ = BNO055_ReadGyroZ();

                // Subtract bias and scale to degrees per second (dps)
                float GyroX = ((float)ReadGyroX - GyroX_bias) / GYRO_SCALE;
                float GyroY = ((float)ReadGyroY - GyroY_bias) / GYRO_SCALE;
                float GyroZ = ((float)ReadGyroZ - GyroZ_bias) / GYRO_SCALE;

                // Apply moving average
                GyroX = moving_average(GyroX_buffer, GyroX);
                GyroY = moving_average(GyroY_buffer, GyroY);
                GyroZ = moving_average(GyroZ_buffer, GyroZ);

                // Integrate angular velocity to get angle (in degrees)
                float dt = 1.0f / SAMPLE_RATE;  // Time step in seconds
                angleX += GyroX * dt;
                angleY += GyroY * dt;
                angleZ += GyroZ * dt;

                // Correct for drift
                angleX -= GYRO_DRIFT_X * dt;
                angleY -= GYRO_DRIFT_Y * dt;
                angleZ -= GYRO_DRIFT_Z * dt;

                // Print live angles
                printf(">Angle Z: %.2f°\r\n", angleZ);
                TIMERS_GetMicroSeconds();

                #endif // PART3_Gyro_Angles
                

                i++;
            }
        }
    }
}
