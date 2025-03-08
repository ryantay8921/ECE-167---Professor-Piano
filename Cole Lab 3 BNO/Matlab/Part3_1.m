% Bias
clc;
clear;
close all;

%% 10 Second Gyro Bias
% Load & store data
TenSecond = readmatrix("TenSecond.csv");
GyroX = (([TenSecond(:,2)]));
GyroY = (([TenSecond(:,3)]));
GyroZ = (([TenSecond(:,4)]));

% Removing non-numeric values
GyroX = (GyroX(~isnan(GyroX)));
GyroY = (GyroY(~isnan(GyroY)));
GyroZ = (GyroZ(~isnan(GyroZ)));

% Calculate the bias
BiasX = abs(mean(GyroX));
BiasY = abs(mean(GyroY));
BiasZ = abs(mean(GyroZ));

% Display the bias values
fprintf('10 Second Gyro Bias Values:\n');
fprintf('Bias X: %.5f\n', BiasX);
fprintf('Bias Y: %.5f\n', BiasY);
fprintf('Bias Z: %.5f\n', BiasZ);

%% 10 Minute Gyro Drift
% Load & storing the data
tenmin = readmatrix("TenMinutesZ.csv");
Timestamp = tenmin(:,1); 
GyroX_10min = tenmin(:,2);
GyroY_10min = tenmin(:,3);
GyroZ_10min = tenmin(:,4);

% Removing non-numeric values
Timestamp = Timestamp(~isnan(Timestamp));
GyroX_10min = GyroX_10min(~isnan(GyroX_10min));
GyroY_10min = GyroY_10min(~isnan(GyroY_10min));
GyroZ_10min = GyroZ_10min(~isnan(GyroZ_10min));

% Correct for bias
correctedX = GyroX_10min - abs(BiasX);
correctedY = GyroY_10min - abs(BiasY);
correctedZ = GyroZ_10min + abs(BiasZ);

% Integrate the smoothed data to compute angle drift
dt = diff(Timestamp);  % Compute time step differences
angleX = cumtrapz(Timestamp, correctedX);
angleY = cumtrapz(Timestamp, correctedY);
angleZ = cumtrapz(Timestamp, correctedZ);

% Converting Timestamp to seconds (1 unit = 10 minutes)
Timestamp_in_seconds = Timestamp * 600; % 10 minutes = 600 seconds
driftX_per_hour = abs((correctedX(end) / Timestamp_in_seconds(end)) * 3600);
driftY_per_hour = abs((correctedY(end) / Timestamp_in_seconds(end)) * 3600);
driftZ_per_hour = abs((correctedZ(end) / Timestamp_in_seconds(end)) * 3600);

% Display drift values
fprintf('Gyro Bias Drift Over 12 Minutes:\n');
fprintf('Drift X: %.4f °/hour\n', driftX_per_hour);
fprintf('Drift Y: %.4f °/hour\n', driftY_per_hour);
fprintf('Drift Z: %.4f °/hour\n', driftZ_per_hour);

% Plot drift over 10 minutes
figure;
plot(Timestamp, angleX, 'r', 'LineWidth', 1.5); hold on;
plot(Timestamp, angleY, 'g', 'LineWidth', 1.5);
plot(Timestamp, angleZ, 'b', 'LineWidth', 1.5);
xlabel('Time (s)');
ylabel('Angle Drift (°)');
title('Gyroscope Bias Drift Over 12 Minutes');
legend('X-axis', 'Y-axis', 'Z-axis');
grid on; 
