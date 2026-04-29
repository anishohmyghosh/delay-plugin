clear; clc; close all;

%% Test Delay Effect

% Define parameters
delay = 1;     % Delay in Seconds
gain = 0.5;    % Gain in dB

% Create delay object
biquad = LongDelay(delay, gain);

% test signal
[x,fs] = audioread("flute.wav");

% Process signal through the biquad filter
y = biquad.process(x, fs);

%% Plot Spectrograms
% Plot input and output signal
figure;
subplot(2,1,1);
plot(x);
title("Input Audio Signal");
xlabel("Sample Index");
ylabel("Amplitude");
subplot(2,1,2);
plot(y);
title("Processed Output Signal with 0.5s Delay");
xlabel("Sample Index");
ylabel("Amplitude");

% On my honor, I have neither given nor received any aid
% on this assignment. Academic dishonesty will result in
% a lower or failing grade for the entire course.
