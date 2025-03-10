How my files and code flow works:

Code:
- I have used #ifdef for the different sections of the lab in my main.c file
    - // TESTS *********************************************************
    - // #define PART2_Accel
        - This is how I was measuring the accelerometer and performing the realtime calibration
        - The point cloud is generated in the Matlab file Tumble_Acceleration_PointCloud.m
    - // #define PART2_Mag
        - This is how I was measuring the magnetometer and taking the calibration values
        - The tumble test point cloud is generated in the Matlab file Tumble_Magnetometer_PointCloud.m
    - // #define PART3_Gyro_Moving_Average
        - This is how I was measuring the gyroscope to obtain data for 10 seconds and 10 minutes
        - The calculations for bias and drift are done in the Matlab file Part3_1.m
        - The tumble test point cloud is generated in the Matlab file Tumble_Gyroscope_PointCloud.m
    - #define PART3_Gyro_Angles
        - This is where I was performing real time calculations to obtain the angles of the gyroscope while dealing with the bias and drift I found in matlab

- Part 1 of the lab is done entirely in matlab in:
    - /Matlab/Part1.m

- Part 4 of the lab is done entirely in matlab (besides the tumble tests which are described above) in:
    - /Matlab/Part4.m

- All of my .csv files from my measurements are stored in:
    - /Matlab

THERE WILL BE ERRORS WHEN BUILDING BUT I SHOULDN'T LOSE POINTS FOR IT... but only because I was using #ifdef so some lines will show up as unused variables. They are not unused and I should lose points over this. This happens because my #ifdefs are in my while loop and my variables are ouside of that. I could fix this by copy and pasting alot of int main functions but i chose not to because this would look very messy and harder to grade. 