% Part 2 Accelerometer point cloud
clear;
close all;
clc;

% Load the data
AccelerometerData = readmatrix("Acceleration_Tumbler.csv");

% Extract the data
TimeStamps = AccelerometerData(:,1);
X = AccelerometerData(:,2);
XScaled = AccelerometerData(:,3);
Y = AccelerometerData(:,6);
YScaled = AccelerometerData(:,7);
Z = AccelerometerData(:,4);
ZScaled = AccelerometerData(:,5);

% Remove NaN values
TimeStamps = TimeStamps(~isnan(TimeStamps));
X = X(~isnan(X));
XScaled = XScaled(~isnan(XScaled));
Y = Y(~isnan(Y));
YScaled = YScaled(~isnan(YScaled));
Z = Z(~isnan(Z));
ZScaled = ZScaled(~isnan(ZScaled));

% Plot the 2 point clouds on sepparate plots but the same window
figure;
hold on;
subplot(1,2,1);
scatter3(X, Y, Z, 10, 'r', 'filled');
title('Uncalibrated Accelerometer Point Cloud');
xlabel('X-axis');
ylabel('Y-axis');
zlabel('Z-axis');
axis equal;
grid on;

subplot(1,2,2);
scatter3(XScaled, YScaled, ZScaled, 10, 'b', 'filled');
title('Calibrated Accelerometer Point Cloud');
xlabel('X-axis');
ylabel('Y-axis');
zlabel('Z-axis');
axis equal;
grid on;