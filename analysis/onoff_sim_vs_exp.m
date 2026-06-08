T_deney   = kayit_Sicaklik(:);
T_setpoint = kayit_Setpoint(:);

t_sim_data = out.tout;    % Simülasyon Zamanı
y_sim_data = out.ON_OFF_SIM;   % Simülasyon Sıcaklığı

Ts = 0.5;

t_deney_vec = (0 : length(T_deney)-1);

figure('Name', 'Karsilastirma Grafigi', 'Color', 'w');
hold on;

plot(t_deney_vec, T_setpoint, 'r--', 'LineWidth', 2, 'DisplayName', 'Hedef (Setpoint)');

plot(t_deney_vec, T_deney, 'b-', 'LineWidth', 1.5, 'DisplayName', 'Deneysel Veri');

plot(t_sim_data, y_sim_data, 'g-.', 'LineWidth', 2, 'DisplayName', 'Simülasyon');

hold off;

grid on;
grid minor;

xlabel('Zaman (sn)', 'FontSize', 12, 'FontWeight', 'bold');
ylabel('Sıcaklık (°C)', 'FontSize', 12, 'FontWeight', 'bold');
title('PCR Sıcaklık Kontrolü: Deney vs Simülasyon', 'FontSize', 14);

legend('Location', 'Best', 'FontSize', 10);

% X ekseni sınırlarını deneyin süresi kadar yapalım ki boşluk kalmasın
xlim([0 max(t_deney_vec)]);
