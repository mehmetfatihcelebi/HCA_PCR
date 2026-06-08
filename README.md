# Peltier Tabanlı PCR Termal Döngü Sistemi — Sistem Tanılama ve Kontrol Kodları

Bu depo, **"PCR Cihazları için Peltier Tabanlı Termoelektrik Sistemin Tasarımı, Modellemesi ve Farklı Kontrol Stratejilerinin Gerçek-Zamanlı Performans Analizi"** başlıklı çalışmada kullanılan gömülü yazılım ve veri-analizi kodlarını içermektedir. Depo, düşük maliyetli, mikrodenetleyici denetimli bir termoelektrik termal döngü prototipinin **sistem tanılaması**, **ON-OFF kontrolü**, **Oransal-İntegral (PI/PID) kontrolü** ve **Harmonik Kontrol Dizileri (HCA/HKD)** yöntemleri ile bunlara ait **performans değerlendirmelerinin** eksiksiz biçimde yeniden üretilebilmesini amaçlamaktadır.

> **Kapsam notu.** ON-OFF ve PID kontrolcüler hem simülasyon ortamında hem de fiziksel prototip üzerinde gerçeklenmiştir. Harmonik Kontrol Dizileri (HCA/HKD) yöntemi ise bu çalışmada yalnızca **simülasyon ortamında** değerlendirilmiş olup donanım üzerinde uygulanmamıştır; karşılaştırma tablolarına potansiyelini göstermek amacıyla dâhil edilmiştir.

---

## 1. Çalışmanın Özeti

Çalışmada, ticari PCR cihazlarının yüksek maliyet ve kapalı mimari kısıtlarına alternatif oluşturmak üzere Peltier (TEC) tabanlı bir termal döngü prototipi tasarlanmış ve üretilmiştir. Sistemin matematiksel modeli iki aşamalı bir süreçle elde edilmiştir: Bang-Bang sürüş verisiyle elde edilen ilk modelin DC kazancının fiziksel sistemle örtüşmediği belirlenerek reddedilmiş; ardından %10–%80 aralığında %10 artışlı bir **PWM basamak testi** uygulanarak, ısıtma ve soğutma fazlarını içeren veriden alt-uzay tahmini (subspace identification) yöntemiyle **2. dereceden bir durum uzayı modeli** %86.55 uyum (best-fit) oranıyla elde edilmiştir.

Elde edilen doğrusallaştırılmış model üzerinde, 95–55–75 °C'lik PCR döngüsü referans alınarak ON-OFF ve PI kontrolcüler tasarlanmış; her iki kontrolcü hem MATLAB/Simulink ortamında simüle edilmiş hem de fiziksel prototip üzerinde gerçek-zamanlı olarak çalıştırılmıştır. Simülasyon–deney karşılaştırmaları aracılığıyla model geçerliliği doğrulanmış ve kontrolcü başarımları RMSE, MAE, yükselme zamanı, aşım ve yerleşme zamanı metrikleri üzerinden niceliksel olarak değerlendirilmiştir.

---

## 2. Donanım Gereksinimleri

Prototipin yeniden üretilmesi için kullanılan başlıca bileşenler aşağıda listelenmiştir.

| Bileşen | Açıklama |
|---|---|
| Mikrodenetleyici | Arduino Mega 2560 |
| Termoelektrik modül | TEC-12706 Peltier modülü |
| Motor sürücü | IBT-2 (BTS7960) çift yönlü sürücü |
| Sıcaklık sensörü | LM35 (analog, 10 mV/°C) |
| Güç dönüştürücü | 5–12 V buck dönüştürücü |
| Güç kaynağı | 24 V DC adaptör |
| Isı yönetimi | Soğutma bloğu + CPU fanı |
| Mekanik gövde | PLA filament ile 3B baskı kutu/kapak ve tüp-sensör tutucu |

Sistem, Peltier modülünün sağlıklı çalışması için gereken 12 V ve maksimum 6 A değerlerini karşılayacak biçimde tasarlanmıştır.

### 2.1. Pin Eşlemesi

Kontrol deneyleri (ON-OFF ve PI sketch'leri) aşağıdaki pin eşlemesini kullanır:

| İşlev | Pin |
|---|---|
| `R_IS` | 22 |
| `L_IS` | 23 |
| `R_EN` | 24 |
| `L_EN` | 25 |
| `R_PWM` (ısıtma) | 5 |
| `L_PWM` (soğutma) | 6 |
| Sıcaklık sensörü (`SENSOR_PIN`) | A0 |

> **Önemli uyarı.** Sistem tanılama veri-toplama betiği (`01_data_collection_sysid.ino`) tarihsel olarak `R_PWM = 9` ve `L_PWM = 10` pinlerini kullanmaktadır. Donanımı yeniden kurarken bu betiği çalıştırmadan önce PWM pinlerinin kullandığınız fiziksel bağlantı ile uyumlu olduğundan emin olunuz; gerekirse betikteki pin tanımlarını kontrol/deney sketch'leriyle (pin 5–6) hizalayınız.

---

## 3. Yazılım Gereksinimleri

- **Arduino IDE** (≥ 1.8.x veya Arduino IDE 2.x) — gömülü sketch'lerin derlenmesi ve yüklenmesi için.
- **MATLAB** (R2022b veya üzeri önerilir) — sistem tanılama ve analiz betikleri için.
  - **System Identification Toolbox** (`ssest`, `iddata`, `detrend`, `compare` fonksiyonları için zorunludur).
  - **Simulink** (kontrolcü simülasyonlarının yürütülmesi ve simülasyon çıktılarının üretilmesi için).
- Seri veri kaydı için bir terminal/kaydedici (ör. Arduino Seri Monitör/Çizici veya harici bir kayıt aracı).

---

## 4. Önerilen Depo Yapısı

Aşağıdaki dizin yapısı, kodların işlevsel akışı yansıtacak biçimde düzenlenmesi için önerilmektedir. Parantez içindeki adlar, tezdeki ekler (EK) ile eşleştirmeyi göstermektedir.

```
.
├── README.md
├── LICENSE
├── firmware/                         # Gömülü yazılım (Arduino)
│   ├── 01_data_collection_sysid.ino  # (EK 2) Sistem tanılama veri toplama
│   ├── 02_onoff_controller.ino       # (EK 4) ON-OFF kontrolcü deneyi
│   └── 03_pi_controller.ino          # (EK 5) PI kontrolcü deneyi
├── identification/                   # Sistem tanılama (MATLAB)
│   └── system_identification.m       # (EK 3) Durum uzayı model tahmini
├── control/                          # Kontrolcü parametre/tasarım betikleri (MATLAB)
│   └── hca_parameter_design.m        # (EK 6) HKD fazör kazanç/parametre hesabı
├── analysis/                         # Performans analizi (MATLAB)
│   ├── onoff_error_metrics.m         # (EK 7) ON-OFF RMSE/MAE + görselleştirme
│   ├── onoff_sim_vs_exp.m            # (EK 8) ON-OFF deney–simülasyon karşılaştırma
│   ├── pi_sim_vs_exp.m               # (EK 9) PI deney–simülasyon karşılaştırma
│   └── pi_error_metrics.m            # (EK 10) PI RMSE/MAE + görselleştirme
├── data/                             # Ölçüm ve simülasyon veri dosyaları
│   └── Peltier_True_SYSTEMID_withoutwait2.mat
└── models/                           # Simulink modelleri (.slx)
    └── peltier_hca_r2022b.slx        # HKD kontrol mimarisi (simülasyon)
```

---

## 5. Yeniden Üretim Akışı (Adım Adım)

Aşağıdaki sıra, ham veriden niceliksel performans sonuçlarına uzanan tam iş akışını tanımlar. Adımların sırasıyla yürütülmesi önerilir; her adım bir sonrakine girdi sağlar.

### Adım 1 — Sistem Tanılama Verisinin Toplanması
**Dosya:** `firmware/01_data_collection_sysid.ino`

Bu sketch, Peltier modülüne %10–%80 aralığında %10'luk artışlarla, hem ısıtma hem soğutma fazlarını kapsayacak şekilde basamaklı bir PWM profili uygular. LM35 sensöründen 0,5 saniye örnekleme periyodu ile sıcaklık verisi okunur ve `currentPWM, sensor, mode` üçlüsü seri port üzerinden aktarılır. Donanımsal zamanlama, Timer1 kesmesiyle (CTC kipi, 256 ön-ölçekleyici, 2 Hz) sağlanır.

1. Sketch'i Arduino Mega 2560'a yükleyiniz.
2. Seri çıktıyı (PWM, sıcaklık, mod) bir veri dosyasına kaydediniz.
3. Kaydedilen veriyi MATLAB değişkenlerine (`pwmData`, `tempData`, `timeData`) dönüştürerek `data/Peltier_True_SYSTEMID_withoutwait2.mat` dosyası olarak saklayınız.

> İlk denemede uygulanan Bang-Bang sürüş yöntemiyle elde edilen modelin Son Değer Teoremine göre fiziksel sistemle örtüşmediği belirlenmiş ve bu nedenle reddedilmiştir. PWM basamak testi, bu yetersizliği gidermek üzere ikinci aşama olarak tasarlanmıştır.

### Adım 2 — Durum Uzayı Modelinin Tahmini
**Dosya:** `identification/system_identification.m`

Bu betik, toplanan PWM–sıcaklık verisini kullanarak alt-uzay tahmini (`ssest`) yöntemiyle 2. dereceden bir durum uzayı modeli oluşturur.

1. `data/Peltier_True_SYSTEMID_withoutwait2.mat` dosyasının MATLAB çalışma yolunda bulunduğundan emin olunuz.
2. Betiği çalıştırınız. Betik, soğutma fazına ait PWM değerlerini negatif işaretleyerek (`PWMDATA_Edited(101:end) = -pwmData(101:end)`) iki yönlü ısı akışını modele dahil eder, `iddata` nesnesi oluşturur, eğilim giderir (`detrend`) ve durum sayısı `nx = 2` ile modeli tahmin eder.
3. Çıktı olarak `A, B, C, D` matrisleri elde edilir ve doğrulama (`compare`) grafiği ile model–veri uyumu (%86.55) görselleştirilir.
4. Elde edilen durum uzayı matrislerini, sonraki adımlardaki Simulink kontrolcü modellerine giriş olarak aktarınız.

### Adım 3 — ON-OFF Kontrolcünün Gerçeklenmesi
**Dosya:** `firmware/02_onoff_controller.ino`

Histerezisli (±0,5 °C) bir ON-OFF kontrolcü, 95–55–75 °C'lik PCR profilini takip edecek biçimde tasarlanmıştır. Setpoint, `millis()` tabanlı modülo zamanlama ile üç aşama arasında geçiş yapar; kontrol kararı her 0,5 saniyede bir Timer1 kesmesiyle güncellenir.

1. Sketch'i prototipe yükleyiniz.
2. Seri çıktıyı (`Setpoint, Sicaklik, Cikis`) kaydederek deneysel takip verisini elde ediniz.
3. Aynı referans ve model ile Simulink ON-OFF simülasyonunu çalıştırarak `out.ON_OFF_SIM` ve `out.tout` çıktılarını üretiniz.

### Adım 4 — PI Kontrolcünün Gerçeklenmesi
**Dosya:** `firmware/03_pi_controller.ino`

PI kontrolcü parametreleri, doğrusallaştırılmış model üzerinde frekans tabanlı ayar yöntemiyle **Kp = 9.02, Ki = 0.2** olarak belirlenmiştir. Betik; integral kelepçeleme (anti-windup), türev filtresi ve PWM ölü-bölge telafisi içerir. Çıkış sınırlandırması ±255 PWM aralığında uygulanır.

1. Sketch'i prototipe yükleyiniz.
2. Seri çıktıyı kaydederek PI takip verisini elde ediniz.
3. Simulink PI simülasyonunu çalıştırarak ilgili simülasyon çıktısını üretiniz.

> **Doğruluk notu.** Yayımlanan makale metninde PI oransal kazancı **Kp = 9.02** olarak belirtilmiştir. Depodaki gömülü sketch'in bir sürümünde bu değer **9.22** olarak görünmektedir. Sonuçları yeniden üretmeden önce makaledeki değer ile kullandığınız sketch'teki değerin tutarlı olduğundan emin olunuz.

### Adım 5 — Performans Analizi ve Karşılaştırma
**Dosyalar:** `analysis/onoff_error_metrics.m`, `analysis/onoff_sim_vs_exp.m`, `analysis/pi_sim_vs_exp.m`, `analysis/pi_error_metrics.m`

Bu betikler, deneysel ve simülasyon verilerini ortak bir zaman eksenine yeniden örnekler (`interp1`), hata sinyalini hesaplar ve **MAE**, **RMSE** ile **maksimum anlık sapma** metriklerini üretir; ayrıca referans takibi, ham hata ve mutlak hata grafiklerini 3×2'lik bir panelde görselleştirir.

1. İlgili kontrolcüye ait deney ve simülasyon verilerini MATLAB çalışma alanına yükleyiniz.
2. Aşağıdaki değişken/alan adlarının verinizle eşleştiğinden emin olunuz:
   - ON-OFF betikleri için deney verisi `kayit_Sicaklik` ve `kayit_Setpoint`; simülasyon çıktısı `out.ON_OFF_SIM`, zaman ekseni `out.tout`.
   - PI betikleri için deney verisi çok sütunlu `data` matrisi (2. sütun setpoint, 3. sütun ölçülen sıcaklık); simülasyon çıktısı `out.PLSBE1000`, zaman ekseni `out.tout`.
3. Betikleri çalıştırarak niceliksel sonuçları ve karşılaştırma grafiklerini elde ediniz.

> Veri dosyalarındaki Simulink sinyal/alan adları (`ON_OFF_SIM`, `PLSBE1000` vb.) kullanılan Simulink modeline bağlıdır. Kendi modelinizdeki çıkış bloğu adlarını analiz betiklerindeki alan adlarıyla eşleştirmeniz gerekebilir.

---

## 6. Harmonik Kontrol Dizileri (HCA / HKD) — Yöntem Açıklaması

PCR termal döngüsünün doğası gereği **periyodik** bir referans takip problemi olması, hata-tabanlı klasik kontrolcülerin (PID) ötesinde, periyodik referans ve bozucular karşısında yüksek başarım gösteren **Harmonik Kontrol Dizileri (HCA)** yönteminin değerlendirilmesini motive etmiştir. Bu çalışmada HCA, yalnızca simülasyon ortamında ele alınmış ve karşılaştırma tablolarına dâhil edilmiştir.

### 6.1. Temel İlke

HCA yöntemi, hatayı yalnızca zaman düzleminde işleyen klasik kontrolcülerin aksine, hata sinyalini **frekans bileşenlerine (harmoniklerine)** ayırarak her bir bileşeni ayrı ayrı denetleme ilkesine dayanır. Sistemdeki sıcaklık hatası, referans sıcaklık ile ölçülen Peltier sıcaklığı arasındaki fark olarak tanımlanır ve yöntem bu hatayı —bir prizmanın beyaz ışığı renklere ayırması benzetmesiyle— harmonik bileşenlerine ayrıştırır.

Yöntem üç temel aşamadan oluşur:

1. **Ayrıştırma (Harmonik Çözümleme).** Zaman düzlemindeki hata sinyali, Yürüyen Fourier Serisi (Running Fourier Series) integrali kullanılarak, belirlenen temel periyot `T` boyunca işlenir ve her bir harmonik için karmaşık (genlik–faz) katsayılar elde edilir:

   ```
   <e>_h(t) = (1/T) ∫_{t-T}^{t} e(τ) · e^{-jhωτ} dτ
   ```

   Burada `ω = 2π/T` temel açısal frekansı, `h` ise harmonik indisini temsil eder. Bu işlem, anlık sıcaklık hatasını genlik ve faz bilgisi taşıyan dinamik fazörlere dönüştürür.

2. **Harmonik Bazlı Kontrol (Kontrolcü Dizisi).** Ayrıştırıcıdan gelen her bir harmonik hata bileşeni, o harmoniğe özel olarak atanmış bir karmaşık-kazançlı PI kontrolcü tarafından işlenir. Yöntemin adındaki *diziler* ifadesi de buradan gelir; dizi biçimindeki kontrolcüler, dizi biçimindeki hata sinyallerine uygulanır:

   ```
   <u>[n] = Kp · <e>[n] + Ki · Ts · Σ <e>[n]
   ```

   `Kp` ve `Ki`, her harmonik için ayrı belirlenen karmaşık kazanç matrisleridir. Bu yapı, Peltier sisteminin ısıl ataletinden kaynaklanan gecikme ve genlik sönümlemelerinin her frekans bileşeni için ayrı ayrı telafi edilmesine olanak verir.

3. **Sentez (Yeniden Birleştirme).** Kontrolcü dizisinden çıkan karmaşık kontrol sinyalleri, Fourier sentezi ile yeniden zaman düzlemine aktarılarak Peltier sürücüsüne gönderilecek nihai kontrol sinyali `u(t)` oluşturulur:

   ```
   u(t) = <u>_0(t) + 2·Re{ Σ_{h=1}^{H} <u>_h(t) · e^{jhωt} }
   ```

Bu mimari sayesinde sistem, tam matematiksel modele ihtiyaç duymadan, periyodik referansı her periyotta "öğrenerek" hatayı asimptotik olarak sıfıra indirir ve **sıfır kalıcı hal hatası (zero steady-state error)** hedefine yönelir. Klasik PID kontrolcüler periyodik referans takibinde sürekli bir faz veya genlik hatası bırakabilirken, HCA bu hatayı harmonik düzeyde bastırır.

### 6.2. Parametre Tasarım Betiği
**Dosya:** `control/hca_parameter_design.m`

Bu MATLAB betiği, HCA simülasyonu için gereken karmaşık kazanç dizilerini hesaplar:

1. Sistem matrislerini (`A, B, C, D`) — Adım 2'de elde edilen durum uzayı modelinden — ve temel parametreleri (`Fs`, `T`, `Ts`, harmonik sayısı `H`) tanımlar.
2. Oransal (`Kp_mag`) ve integral (`Ki_mag`) kazançlarının genlik dizilerini, harmonik sönümleme paydalarıyla (ör. `sqrt(3)/(n·pi)`) hesaplar.
3. Her harmonik için faz açılarını (`Kp_deg`, `Ki_deg`) atar ve fazörleri kartezyen bileşenlere (`Kp_real`, `Kp_imag`, `Ki_real`, `Ki_imag`) dönüştürür.
4. Hesaplanan parametreleri çalışma alanına yazdıktan sonra Simulink modelini (`sim("peltier_hca_r2022b.slx")`) çağırarak simülasyonu yürütür.

> **Yeniden üretim notu.** Betikteki kazanç genlikleri ve faz açıları, deneme-yanılma yoluyla iyi sonuç veren ampirik katsayılar olarak belirlenmiştir. Betik içinde temel parametreler iki kez tanımlanmaktadır (`H = 10` ve ardından `H = 4`); simülasyonda etkin olan değerlerin amaçladığınız harmonik sayısıyla tutarlı olduğundan emin olunuz. Simulink model dosyasının (`peltier_hca_r2022b.slx`) MATLAB çalışma yolunda bulunması gerekir.

### 6.3. Değerlendirme ve Sınırlılıklar

Simülasyon sonuçları, HCA yönteminin —ilk periyot hariç— periyodik referansa yüksek doğrulukla uyumlandığını ve klasik kontrolcülere kıyasla geçici hâl başarımında belirgin bir iyileşme sağladığını göstermiştir. HCA, yaklaşık **10 saniyelik yükselme zamanı** ile PI kontrolcünün önüne geçmiş; bu da PCR gibi zaman-kritik ve tekrarlı termal çevrimlerde çevrim süresinin kısaltılması açısından önemli bir potansiyel ortaya koymuştur.

Bununla birlikte, yöntemin **sınırlı sayıda harmonik** ile modellenmesi nedeniyle gözlenen yüksek aşım (~10 °C), HCA'nın doğrudan donanıma aktarılmadan önce ek sönümleme veya hibrit kontrol stratejileriyle (ör. PI ile birlikte) desteklenmesi gerektiğine işaret etmektedir. Dolayısıyla bu çalışmada PI ve HCA, birbirinin alternatifi olmaktan çok farklı performans hedeflerine hizmet eden **tamamlayıcı** yöntemler olarak değerlendirilmektedir: PI kontrolcü kararlılık, dayanıklılık ve uygulama kolaylığı sunarken; HCA, sistemin periyodik yapısından yararlanarak yüksek hızlı kontrol stratejileri için bir araştırma-geliştirme potansiyeli taşımaktadır.

---

## 7. Sonuçların Özeti

| Performans Kriteri | ON-OFF (Deneysel) | PI (Deneysel) | HCA (Simülasyon) |
|---|---|---|---|
| Yükselme Zamanı (sn) | ≈ 20 | ≈ 16 | ≈ 10 |
| Maksimum Aşım (°C) | 1–2 | ≈ 3 | ≈ 10 |
| Yerleşme Zamanı (sn) | ∞ (tanımsız) | 25 | 15 |
| MAE (°C) | 4,83 | 4,20 | — |
| RMSE (°C) | 10,79 | 8,55 | — |

Sonuçlar, ON-OFF kontrolcünün anahtarlamalı yapısı gereği referans etrafında kalıcı salınım üreterek tanımsız bir yerleşme süresine sahip olduğunu; buna karşılık PI kontrolcünün integral etkisiyle kalıcı hal hatasını bastırarak referansı kararlı, dayanıklı ve öngörülebilir biçimde takip ettiğini göstermektedir. Simülasyon ortamında değerlendirilen HCA yöntemi ise en kısa yükselme zamanını sunarak yüksek hızlı termal döngü uygulamaları için belirgin bir potansiyel ortaya koymuş; ancak sınırlı harmonik sayısından kaynaklanan yüksek aşımı nedeniyle donanım uygulamasından önce ek sönümleme/hibrit yaklaşımlar gerektirdiğine işaret etmiştir.

---

## 8. Atıf

Bu depoyu veya kodları kullanmanız hâlinde aşağıdaki çalışmaya atıf yapmanız rica olunur:

> IRCI, F. T., NAKAY, M. Y., YILDIRIM, A., ÇELEBİ, M. F., & DOĞRUEL, M. (2026). *Design, Modeling, and Real-Time Performance Analysis of Peltier-Based Thermoelectric Systems and Different Control Strategies for PCR Devices.* Çukurova University, Journal of the Faculty of Engineering, 39(2), 287–300. DOI: 10.33988/auvfd.1221352

```bibtex
@article{irci2026pcr,
  title   = {Design, Modeling, and Real-Time Performance Analysis of Peltier-Based
             Thermoelectric Systems and Different Control Strategies for PCR Devices},
  author  = {IRCI, F{\i}rat T{\"u}rker and NAKAY, Muzaffer Ya{\u{g}}{\i}z and
             YILDIRIM, Alper and {\c{C}}ELEB{\.I}, Mehmet Fatih and DO{\u{G}}RUEL, Murat},
  journal = {{\c{C}}ukurova University, Journal of the Faculty of Engineering},
  volume  = {39},
  number  = {2},
  pages   = {287--300},
  year    = {2026},
  doi     = {10.33988/auvfd.1221352}
}
```

---

## 9. Lisans

Çalışma kapsamındaki tüm deney verileri ve kodlar, ilerideki araştırmacıların deneyleri tekrarlayabilmesi ve simülasyon ortamlarında kullanabilmesi amacıyla **açık kaynak** olarak paylaşılmaktadır. Depoya bir `LICENSE` dosyası eklenmesi (ör. MIT veya CC BY 4.0) önerilir.

---

## 10. İletişim

Sorumlu yazar: **Dr. Öğr. Üyesi Mehmet Fatih ÇELEBİ** — fatih.celebi@marmara.edu.tr
Marmara Üniversitesi, Teknoloji Fakültesi, Mekatronik Mühendisliği Bölümü, İstanbul, Türkiye
