%% 1. VERİ HAZIRLIĞI VE SENKRONİZASYON

Ts = 0.5;

Hedef_Sure = 1000;
Max_Ornek_Sayisi = round(Hedef_Sure / Ts) + 1;

if size(data, 1) > Max_Ornek_Sayisi
    data = data(1:Max_Ornek_Sayisi, :);
end

N = size(data, 1);
t_deney = (0:N-1)' * Ts;
T_setpoint = data(:, 2);
T_deney    = data(:, 3);

try

    T_sim_raw = out.PLSBE1000;
    t_sim_raw = out.tout;
catch
    error('Simulink verisi bulunamadı!');
end

T_sim_resampled = interp1(t_sim_raw, T_sim_raw, t_deney, 'linear', 'extrap');

%% 2. HATA VE PERFORMANS HESAPLAMALARI
% --- DENEY ---
e_deney = T_setpoint - T_deney;
MAE_deney = mean(abs(e_deney));
RMSE_deney = sqrt(mean(e_deney.^2));
Max_Hata_deney = max(abs(e_deney));

% --- SİMÜLASYON ---
e_sim = T_setpoint - T_sim_resampled;
MAE_sim = mean(abs(e_sim));
RMSE_sim = sqrt(mean(e_sim.^2));
Max_Hata_sim = max(abs(e_sim));

%% 3. SONUÇLARI YAZDIRMA
fprintf('\n=========================================\n');
fprintf('   PI KONTROLCÜ PERFORMANS ANALİZİ    \n');
fprintf('=========================================\n');
fprintf('\n--- DENEY SONUÇLARI ---\n');
fprintf('Ortalama Mutlak Hata (MAE)    : %.4f °C\n', MAE_deney);
fprintf('Kök Ortalama Kare Hata (RMSE) : %.4f\n', RMSE_deney);
fprintf('Maksimum Anlık Sapma          : %.4f °C\n', Max_Hata_deney);

fprintf('\n--- SİMÜLASYON SONUÇLARI ---\n');
fprintf('Ortalama Mutlak Hata (MAE)    : %.4f °C\n', MAE_sim);
fprintf('Kök Ortalama Kare Hata (RMSE) : %.4f\n', RMSE_sim);
fprintf('Maksimum Anlık Sapma          : %.4f °C\n', Max_Hata_sim);
fprintf('-------------------------------------------\n');

%% 4. GELİŞMİŞ GÖRSELLEŞTİRME (3x2 Grid)
figure('Name', 'Detaylı Performans Analizi', 'Color', 'w', 'Position', [50 50 1200 800]);

% --- SATIR 1: REFERANS TAKİBİ ---
subplot(3, 2, 1);
plot(t_deney, T_setpoint, 'r--', 'LineWidth', 1.5); hold on;
plot(t_deney, T_deney, 'b', 'LineWidth', 1.5);
title('DENEY: Sıcaklık Takibi');
legend('Hedef', 'Ölçülen', 'Location', 'SouthEast');
ylabel('Sıcaklık (°C)'); grid on; axis tight;

subplot(3, 2, 2);
plot(t_deney, T_setpoint, 'r--', 'LineWidth', 1.5); hold on;
plot(t_deney, T_sim_resampled, 'm', 'LineWidth', 1.5);
title('SİMÜLASYON: Sıcaklık Takibi');
legend('Hedef', 'Model Çıktısı', 'Location', 'SouthEast');
ylabel('Sıcaklık (°C)'); grid on; axis tight;

% --- SATIR 2: HAM HATA ---
subplot(3, 2, 3);
plot(t_deney, e_deney, 'k', 'LineWidth', 1);
yline(0, 'r--');
title(['DENEY: Kök Ortalama Kare Hata (RMSE: ' num2str(RMSE_deney, '%.2f') ')']);
ylabel('Hata (°C)'); grid on; axis tight;

subplot(3, 2, 4);
plot(t_deney, e_sim, 'b', 'LineWidth', 1);
yline(0, 'r--');
title(['SİMÜLASYON: Kök Ortalama Kare Hata (RMSE: ' num2str(RMSE_sim, '%.2f') ')']);
ylabel('Hata (°C)'); grid on; axis tight;

% --- SATIR 3: MUTLAK HATA VE MAE ---
subplot(3, 2, 5);
area(t_deney, abs(e_deney), 'FaceColor', [0.8 0.9 1], 'EdgeColor', 'b'); hold on;
yline(MAE_deney, 'r-', ['MAE: ' num2str(MAE_deney, '%.2f')], 'LineWidth', 2);
title('DENEY: Mutlak Hata Analizi');
ylabel('|Hata| (°C)'); xlabel('Zaman (sn)'); grid on; axis tight;

subplot(3, 2, 6);
area(t_deney, abs(e_sim), 'FaceColor', [0.9 0.8 0.9], 'EdgeColor', 'm'); hold on;
yline(MAE_sim, 'r-', ['MAE: ' num2str(MAE_sim, '%.2f')], 'LineWidth', 2);
title('SİMÜLASYON: Mutlak Hata Analizi');
ylabel('|Hata| (°C)'); xlabel('Zaman (sn)'); grid on; axis tight;
