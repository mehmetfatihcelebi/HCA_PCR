% clear; close all; clc;
% =================================================================
% A. TEMEL SİSTEM PARAMETRELERİ
% =================================================================
Fs = 2; T = 300; Ts = 1 / Fs;
N = round(T / Ts);
H = 10; % Updated to 10 harmonics
A = [ 0.0074,  0.0600;
     -0.2816, -0.7300];
B = 1.0e-03 * [-0.0358;
                0.9907];
C = [356.8079, -1.7213];
D = 0;
% =================================================================
% B. FAZÖR GİRİŞ PARAMETRELERİ (3 HARMONİK - BASİTLEŞTİRİLMİŞ)
% =================================================================
Fs = 2; T = 300; Ts = 1 / Fs;
N = round(T / Ts);
H = 4; % Toplam harmonik sayısı

Kp = 3.416;
Ki = 0.02;
a0 = 65/100; % DC Bileşen

% Oransal (P) Kazançları (Genlik) - 4 Eleman (DC + 3 Harmonik)
% Senin başarılı bulduğun katsayıları koruyoruz:
Kp_mag_base = [0.83; 0.62; 0.86; 0.99];

Kp_mag = zeros(H+1, 1);
Kp_mag(1) = Kp * a0;
for n = 1:H
    Kp_mag(n+1) = Kp * (Kp_mag_base(n) * sqrt(3) / (1 * pi));
end

% Kp Faz Açısı
Kp_deg = [0; 0; 0; 0; 0];

% İntegral (I) Kazançları (Genlik) - 4 Eleman
Ki_mag_base = [0.03; 0.01; 0.04; 0.02];

Ki_mag = zeros(H+1, 1);
Ki_mag(1) = Ki ;
for n = 1:H
    % n*pi paydası ile harmonik sönümlemesi
    Ki_mag(n+1) = Ki * (Ki_mag_base(n) * sqrt(3) / (n * pi));
end

% İntegral Faz Açısı (Ki_deg)
% Senin paylaştığın ilk 3 başarılı faz değeri:
Ki_deg = [10; 30; 32; 25; 16];

% =================================================================
% C. FAZÖRDEN KARTEZYENE DÖNÜŞÜM
% =================================================================
Phases_Kp_rad = deg2rad(Kp_deg);
Phases_Ki_rad = deg2rad(Ki_deg);
Kp_real = Kp_mag .* cos(Phases_Kp_rad);
Kp_imag = Kp_mag .* sin(Phases_Kp_rad);
Ki_real = Ki_mag .* cos(Phases_Ki_rad);
Ki_imag = Ki_mag .* sin(Phases_Ki_rad);

sim("peltier_hca_r2022b.slx");
