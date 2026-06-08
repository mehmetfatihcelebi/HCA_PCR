Ts = 0.5;                       % Deney örnekleme süresi
Hedef_Sure = 1000;              % Simülasyon/Deney hedeflenen süresi

Max_Ornek_Sayisi = round(Hedef_Sure / Ts) + 1;

if size(data, 1) > Max_Ornek_Sayisi
    data = data(1:Max_Ornek_Sayisi, :);
end

N = size(data, 1);
t_deney    = (0:N-1)' * Ts;     % Deney için zaman vektörü oluşturuluyor
T_setpoint = data(:, 2);        % Setpoint (2. Sütun)
T_deney    = data(:, 3);        % Ölçülen Sıcaklık (3. Sütun)

try
    t_sim_raw = out.tout;

    raw_sim = out.PLSBE1000;

    if isa(raw_sim, 'timeseries')
        T_sim_vals = raw_sim.Data; % Eğer nesne ise .Data ile al
    elseif isstruct(raw_sim)
        T_sim_vals = raw_sim.signals.values; % Eğer yapı ise signals.values ile al
    else
        T_sim_vals = raw_sim; % Direkt dizi ise olduğu gibi al
    end

catch ME
    error('Simülasyon verisi çekilirken hata oluştu: %s', ME.message);
end

figure('Name', 'PI Kontrolcü Performans Analizi', 'Color', 'w', 'NumberTitle', 'off');
hold on;

plot(t_deney, T_setpoint, 'r--', 'LineWidth', 2, 'DisplayName', 'Hedef (Setpoint)');

plot(t_deney, T_deney, 'b-', 'LineWidth', 1.5, 'DisplayName', 'Deneysel Veri (PI)');

plot(t_sim_raw, T_sim_vals, 'g-.', 'LineWidth', 2, 'DisplayName', 'Simülasyon (PI)');

hold off;

grid on;
grid minor;

xlabel('Zaman (sn)', 'FontSize', 12, 'FontWeight', 'bold');
ylabel('Sıcaklık (°C)', 'FontSize', 12, 'FontWeight', 'bold');
title('PI Kontrolcü: Deney ve Simülasyon Karşılaştırması', 'FontSize', 14);

legend('Location', 'Best', 'FontSize', 10);

xlim([0 max(t_deney)]);          % Grafiği deney süresine göre sınırla
ylim([min(T_deney)-5 100]);      % Y eksenini sıcaklığa göre ayarla

set(gca, 'FontSize', 11);        % Yazı tiplerini büyüt
