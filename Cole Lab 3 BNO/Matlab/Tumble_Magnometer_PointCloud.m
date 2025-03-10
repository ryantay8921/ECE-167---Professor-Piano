% Part 2 Magnetometer point cloud
clear;
close all;
clc;

% Load the data
MagnometerData = readmatrix("Magnometer_Tumbler.csv");

% Extract the data
TimeStamps = MagnometerData(:,1);
X = MagnometerData(:,6);
XCalibrated = MagnometerData(:,3);
Y = MagnometerData(:,7);
YCalibrated = MagnometerData(:,4);
Z = MagnometerData(:,2);
ZCalibrated = MagnometerData(:,5);

% Remove NaN values
TimeStamps = TimeStamps(~isnan(TimeStamps));
X = X(~isnan(X));
XCalibrated = XCalibrated(~isnan(XCalibrated));
Y = Y(~isnan(Y));
YCalibrated = YCalibrated(~isnan(YCalibrated));
Z = Z(~isnan(Z));
ZCalibrated = ZCalibrated(~isnan(ZCalibrated));

% Plot the 2 point clouds on separate plots but the same window
figure;
hold on;
subplot(1,2,1);
scatter3(X, Y, Z, 10, 'r', 'filled');
title('Uncalibrated Magnetometer Point Cloud');
xlabel('X-axis');
ylabel('Y-axis');
zlabel('Z-axis');
axis equal;
grid on;

subplot(1,2,2);
scatter3(XCalibrated, YCalibrated, ZCalibrated, 10, 'b', 'filled');
title('Calibrated Magnetometer Point Cloud');
xlabel('X-axis');
ylabel('Y-axis');
zlabel('Z-axis');
axis equal;
grid on;