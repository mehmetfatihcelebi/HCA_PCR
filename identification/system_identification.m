clear; clc; close all;

%% LOAD DATA
load("Peltier_True_SYSTEMID_withoutwait2.mat");

% Force column vectors (VERY IMPORTANT)
pwmData  = pwmData(:);
tempData = tempData(:);
timeData = timeData(:);

%% EDIT PWM (Cooling = negative)
PWMDATA_Edited = pwmData;
PWMDATA_Edited(101:end) = -pwmData(101:end);

%% SAMPLING TIME
Ts = mean(diff(timeData));

%% CREATE IDENTIFICATION DATA OBJECT
data = iddata(tempData, PWMDATA_Edited, Ts);
data = detrend(data);

%% STATE-SPACE IDENTIFICATION
nx = 2;   % number of states

opt = ssestOptions;
opt.EnforceStability = true;
opt.Display = 'on';

sys_ss = ssest(data, nx, opt);

%% EXTRACT STATE-SPACE MATRICES
[A, B, C, D] = ssdata(sys_ss);

disp('A ='); disp(A)
disp('B ='); disp(B)
disp('C ='); disp(C)
disp('D ='); disp(D)

%% VALIDATION
figure;
compare(data, sys_ss);
title('State-Space Model Validation');

%% SIMULATION
t = timeData - timeData(1);
temp_hat = lsim(sys_ss, PWMDATA_Edited, t);

figure;
plot(t, tempData, 'LineWidth', 1.5); hold on;
plot(t, temp_hat, '--', 'LineWidth', 1.5);
grid on;
xlabel('Time (s)');
ylabel('Temperature (°C)');
legend('Measured','State-Space Model');
title('Peltier Temperature Response');
