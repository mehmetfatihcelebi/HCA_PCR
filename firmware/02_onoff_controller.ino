// -------- SABİTLER VE AYARLAR --------
#define SUPPLY_VOLTAGE     5.0
#define ADC_RESOLUTION     1023.0

// --- PIN TANIMLARI (Arduino Mega) ---
const int R_IS  = 22;
const int L_IS  = 23;
const int R_EN  = 24;
const int L_EN  = 25;
const int R_PWM = 5;  // Isıtma
const int L_PWM = 6;  // Soğutma
const int SENSOR_PIN = A0;

// --- ON-OFF KONTROL PARAMETRELERİ ---
// Histerezis (Tolerans): Sıcaklığın setpoint etrafında ne kadar oynamasına izin vereceğimiz.
// Örneğin 1.0 ise: Hedef 95 iken, 94'ün altına düşerse ısıtır, 96'nın üzerine çıkarsa soğutur.
float hysteresis = 0.5;

// --- YENİ DÖNGÜ AYARLARI (PCR Profili) ---
float temp1 = 95.0; // 1. Aşama (Denaturation)
float temp2 = 55.0; // 2. Aşama (Annealing)
float temp3 = 75.0; // 3. Aşama (Extension)

unsigned long stepDuration = 100000; // Her adım 100 saniye (100.000 ms)
unsigned long totalCycleDuration = 300000; // Toplam döngü 300 saniye (3 x 100sn)

// --- DEĞİŞKENLER ---
volatile bool runControl = false; // İsmini runPID'den runControl'e çevirdik
float out = 0.0;
float measurement = 0.0;
float setpoint = 0.0;

void setup() {
  Serial.begin(115200);

  pinMode(SENSOR_PIN, INPUT);
  pinMode(R_EN, OUTPUT);
  pinMode(L_EN, OUTPUT);
  pinMode(R_PWM, OUTPUT);
  pinMode(L_PWM, OUTPUT);

  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  // --- TIMER 1 AYARLARI (Arduino Mega - 2 Hz) ---
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A = 31249;             // 0.5 saniye @ 16MHz, 256 prescaler
  TCCR1B |= (1 << WGM12);    // CTC Mod
  TCCR1B |= (1 << CS12);     // 256 Prescaler
  TIMSK1 |= (1 << OCIE1A);   // Kesmeyi aktif et
  sei();
}

// Donanımsal Timer Kesmesi
ISR(TIMER1_COMPA_vect) {
  runControl = true;
}

// PID yerine geçen On-Off Fonksiyonu
float calculateOnOff(float target, float current) {
  // Eğer sıcaklık (Hedef - Tolerans)'tan düşükse TAM GÜÇ ISIT
  if (current < (target - hysteresis)) {
    return 150.0; // Pozitif değer Isıtma
  }
  // Eğer sıcaklık (Hedef + Tolerans)'tan yüksekse TAM GÜÇ SOĞUT
  else if (current > (target + hysteresis)) {
    return -255.0; // Negatif değer Soğutma
  }
  // Aradaki değerlerde ise HİÇBİR ŞEY YAPMA (Sistemi dinlendir)
  else {
    return 0.0;
  }
}

void drivePeltier(float controlSignal) {
  // On-Off mantığında ara değer (PWM) yoktur, ya 0 ya 255'tir.
  // Ancak fonksiyon yapısını koruduk.

  int pwmVal = (int)abs(controlSignal);

  // Güvenlik: PWM sınırla (Zaten 255 gönderiyoruz ama koruyalım)
  if (pwmVal > 255) pwmVal = 255;

  if (controlSignal > 0) { // ISITMA
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, pwmVal);
  }
  else if (controlSignal < 0) { // SOĞUTMA
    analogWrite(R_PWM, pwmVal);
    analogWrite(L_PWM, 0);
  }
  else { // KAPALI (0)
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, 0);
  }
}

float okuSicaklik() {
  double toplam = 0.0;
  for (int i = 0; i < 20; i++) {
    toplam += analogRead(SENSOR_PIN);
  }
  double ortalamaADC = toplam / 20.0;
  return (ortalamaADC * 5.0 / 1023.0) * 100.0; // LM35
}

void loop() {
  unsigned long currentMillis = millis();

  // --- 3 AŞAMALI ZAMANLAMA MANTIĞI (Aynen Korundu) ---
  unsigned long cyclePosition = currentMillis % totalCycleDuration;

  if (cyclePosition < stepDuration) {
    setpoint = temp1; // 95 Derece
  }
  else if (cyclePosition < (stepDuration * 2)) {
    setpoint = temp2; // 55 Derece
  }
  else {
    setpoint = temp3; // 75 Derece
  }

  // --- KONTROL DÖNGÜSÜ ---
  if (runControl) {
    runControl = false;

    measurement = okuSicaklik();

    // PID yerine On-Off fonksiyonunu çağırıyoruz
    out = calculateOnOff(setpoint, measurement);

    drivePeltier(out);

    // Serial Plotter için çıktı
    Serial.print("Setpoint:"); Serial.print(setpoint);
    Serial.print(",");
    Serial.print("Sicaklik:"); Serial.print(measurement);
    Serial.print(",");
    // Grafikte okunabilir olması için çıkışı ölçekliyoruz
    Serial.print("Cikis:"); Serial.println(out / 5.0);
  }
}
