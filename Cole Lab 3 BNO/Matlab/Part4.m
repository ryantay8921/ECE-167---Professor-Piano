% Part 4
clc;
clear;
close all;

% Number of data points to generate
npts = 1000;

% Anoise: Simulated accelerometer data
% Hnoise: Simulated magnetometer data
% Adist: Distortion matrix (3 x 3 matrix)
% Bdist: Bias vector (3 x 1 vector)

% Generate simulated tumble data
[Anoise, Hnoise, Adist, Bdist] = CreateTumbleData(npts);

%% Pre-Calibration
% Calculate the norm of the pre-calibration data
accel_norm_pre = vecnorm(Anoise, 2, 2);  % 2-norm for each row
mag_norm_pre = vecnorm(Hnoise, 2, 2);    % 2-norm for each row

kstep = 10;         % Number of iterations for calibration
plotFlag = true;    % Flag to plot the calibration process

% Calibrate the Data
[Atilde_accel, Btilde_accel] = CalibrateEllipsoidData3D(Anoise(:, 1), Anoise(:, 2), Anoise(:, 3), kstep, plotFlag);
[A_corr_X, A_corr_Y, A_corr_Z] = CorrectEllipsoidData3D(Anoise(:, 1), Anoise(:, 2), Anoise(:, 3), Atilde_accel, Btilde_accel);
A_calibrated = [A_corr_X', A_corr_Y', A_corr_Z'];

% Calibrate magnetometer data
[Atilde_mag, Btilde_mag] = CalibrateEllipsoidData3D(Hnoise(:, 1), Hnoise(:, 2), Hnoise(:, 3), kstep, plotFlag);
[H_corr_X, H_corr_Y, H_corr_Z] = CorrectEllipsoidData3D(Hnoise(:, 1), Hnoise(:, 2), Hnoise(:, 3), Atilde_mag, Btilde_mag);
H_calibrated = [H_corr_X', H_corr_Y', H_corr_Z'];

%% Post-Calibration 
% Calculate the norm of the post-calibration data
accel_norm_post = vecnorm(A_calibrated, 2, 2);  % 2-norm for each row
mag_norm_post = vecnorm(H_calibrated, 2, 2);    % 2-norm for each row

% Plot pre-calibration norms
figure;
subplot(2, 1, 1);
plot(accel_norm_pre, 'b');
title('Pre-Calibration Accelerometer Norm');
xlabel('Sample');
ylabel('Norm (raw units)');
grid on;

subplot(2, 1, 2);
plot(mag_norm_pre, 'r');
title('Pre-Calibration Magnetometer Norm');
xlabel('Sample');
ylabel('Norm (raw units)');
grid on;

% Plot post-calibration norms
figure;
subplot(2, 1, 1);
plot(accel_norm_post, 'b');
title('Post-Calibration Accelerometer Norm');
xlabel('Sample');
ylabel('Norm (raw units)');
grid on;

subplot(2, 1, 2);
plot(mag_norm_post, 'r');
title('Post-Calibration Magnetometer Norm');
xlabel('Sample');
ylabel('Norm (raw units)');
grid on;


%% CONSOLE OUTPUTS
% Calculate mean and standard deviation of the norms
accel_mean_pre = mean(accel_norm_pre);
accel_std_pre = std(accel_norm_pre);
mag_mean_pre = mean(mag_norm_pre);
mag_std_pre = std(mag_norm_pre);

accel_mean_post = mean(accel_norm_post);
accel_std_post = std(accel_norm_post);
mag_mean_post = mean(mag_norm_post);
mag_std_post = std(mag_norm_post);

% Display results
fprintf('Accelerometer Pre-Calibration: Mean = %.4f, Std = %.4f\n', accel_mean_pre, accel_std_pre);
fprintf('Accelerometer Post-Calibration: Mean = %.4f, Std = %.4f\n', accel_mean_post, accel_std_post);
fprintf('Magnetometer Pre-Calibration: Mean = %.4f, Std = %.4f\n', mag_mean_pre, mag_std_pre);
fprintf('Magnetometer Post-Calibration: Mean = %.4f, Std = %.4f\n', mag_mean_post, mag_std_post);

% Compare estimated distortion matrix (Atilde) with the actual distortion matrix (Adist)
fprintf('Actual Distortion Matrix (Adist):\n');
disp(Adist);
fprintf('Estimated Distortion Matrix (Atilde_accel):\n');
disp(Atilde_accel);
fprintf('Actual Bias Vector (Bdist):\n');
disp(Bdist);
fprintf('Estimated Bias Vector (Btilde_accel):\n');
disp(Btilde_accel);