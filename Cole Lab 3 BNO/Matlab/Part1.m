% Part1_EllipseCalibration.m
clear;
close all;
clc;

% Load the data
EllipseXYData;  % Load the simulated ellipse data (Xmeas, Ymeas, R)

% Calibrate the ellipse data
x = Xmeas;  % Raw X measurements
y = Ymeas;  % Raw Y measurements
kstep = 10;  % Number of iterations for calibration
plotFlag = 1;  % Set to 1 to enable plotting

% Calibrate the ellipse data
[Atilde, Btilde] = MY_CalibrateEllipseData2D(x, y, kstep);

% Correct the data
[Xcorr, Ycorr] = MY_CorrectEllipseData2D(Xmeas, Ymeas, Atilde, Btilde);

% Calculate the norm of the pre-calibration and post-calibration data
norm_pre = sqrt(Xmeas.^2 + Ymeas.^2);  % Pre-calibration norm
norm_post = sqrt(Xcorr.^2 + Ycorr.^2);  % Post-calibration norm

% Calculate mean and standard deviation of the norms
mean_pre = mean(norm_pre);
std_pre = std(norm_pre);
mean_post = mean(norm_post);
std_post = std(norm_post);

% Display results
fprintf('Pre-Calibration: Mean = %.4f, Std = %.4f\n', mean_pre, std_pre);
fprintf('Post-Calibration: Mean = %.4f, Std = %.4f\n', mean_post, std_post);

%% Custom Functions
% As I understand it, we arent supposed to call the professor's functions but rather, perform the calculations on our own. 
% Even though the 2D functions are already written for us...
function [Atilde, Btilde] = MY_CalibrateEllipseData2D(x, y, kstep)
    % Initialize transformation matrices
    Atilde = [1 0; 0 1];  % Identity matrix
    Btilde = zeros(2, 1);  % Zero vector

    % Initialize variables
    xi = x;
    yi = y;

    % Prepare matrices for least squares
    M = zeros(2 * length(xi), 6);
    Y = zeros(2 * length(xi), 1);

    % Plot initial data
        figure;
        r = 1.0;  % Radius of the unit circle
        th = linspace(0, 2*pi, 360);  % Angles for unit circle
        plot(r * cos(th), r * sin(th), 'k-', 'LineWidth', 1.5);  % Unit circle
        hold on;
        plot(xi, yi, 'r.');  % Pre-calibration data
        title('Pre-Calibration Ellipse Data');
        xlabel('X');
        ylabel('Y');
        axis equal;
        grid on;

    % Iterative calibration
    for k = 1:kstep
        for i = 1:length(xi)
            M(2*i-1, :) = [xi(i) yi(i) 0 0 1 0];
            M(2*i, :) = [0 0 xi(i) yi(i) 0 1];
            Y(2*i-1:2*i) = (1 / norm([xi(i); yi(i)])) * [xi(i); yi(i)];
        end

        % Solve for transformation parameters
        p = M \ Y;
        Akplus = reshape(p(1:4), 2, 2);
        Bkplus = p(5:6);

        % Update data points
        xyplus = (Akplus * [xi'; yi'])';
        xi = xyplus(:, 1) + Bkplus(1);
        yi = xyplus(:, 2) + Bkplus(2);

        % Update cumulative transformations
        Btilde = Akplus * Btilde + Bkplus;
        Atilde = Akplus * Atilde;

        % Plot intermediate results
            plot(xi, yi, '.');
    end

    % Plot final results
        figure;
        plot([sqrt(x.^2 + y.^2), sqrt(xi.^2 + yi.^2)], '.');
        legend('Pre-Calibration', 'Post-Calibration');
        title('Norm of Data Pre- and Post-Calibration');
        xlabel('Sample');
        ylabel('Norm');
        grid on;
end

function [Xcorr, Ycorr] = MY_CorrectEllipseData2D(Xmeas, Ymeas, Atilde, Btilde)
    % Correct the ellipse data using the calibration parameters
    Xcorr = zeros(size(Xmeas));
    Ycorr = zeros(size(Ymeas));

    for i = 1:length(Xmeas)
        xy = Atilde * [Xmeas(i); Ymeas(i)] + Btilde;
        Xcorr(i) = xy(1);
        Ycorr(i) = xy(2);
    end

    % Plot the corrected data
    figure;
    plot(Xmeas, Ymeas, 'r.', Xcorr, Ycorr, 'b.');
    legend('Pre-Calibration', 'Post-Calibration');
    title('Ellipse Data Before and After Correction');
    xlabel('X');
    ylabel('Y');
    axis equal;
    grid on;
end