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

// --- PID KATSAYILARI ---
float Kp = 9.22;
float Ki = 0.2;
float Kd = 0.0;

// --- PID PARAMETRELERİ ---
float T = 0.5;      // Örnekleme periyodu (Timer ayarıyla aynı: 0.5 sn)
float tau = 0.1;    // Türev filtresi
float limMin = -255.0;
float limMax = 255.0;
float limMinInt = -200.0;
float limMaxInt = 200.0;

// --- YENİ DÖNGÜ AYARLARI (PCR Profili) ---
float temp1 = 95.0; // 1. Aşama (Denaturation)
float temp2 = 55.0; // 2. Aşama (Annealing)
float temp3 = 75.0; // 3. Aşama (Extension)

unsigned long stepDuration = 100000; // Her adım 100 saniye (100.000 ms)
unsigned long totalCycleDuration = 300000; // Toplam döngü 300 saniye (3 x 100sn)

// --- DEĞİŞKENLER ---
volatile bool runPID = false;
float integrator = 0.0;
float prevError = 0.0;
float differentiator = 0.0;
float prevMeasurement = 0.0;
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
  runPID = true;
}

float calculatePID(float target, float current) {
  float error = target - current;

  // Proportional (P)
  float proportional = Kp * error;

  // Integral (I)
  integrator += 0.5f * Ki * T * (error + prevError);
  if (integrator > limMaxInt) integrator = limMaxInt;
  else if (integrator < limMinInt) integrator = limMinInt;

  // Derivative (D)
  differentiator = -(2.0f * Kd * (current - prevMeasurement)
                   + (2.0f * tau - T) * differentiator)
                   / (2.0f * tau + T);

  float pidOut = proportional + integrator + differentiator;

  if (pidOut > limMax) pidOut = limMax;
  else if (pidOut < limMin) pidOut = limMin;

  prevError = error;
  prevMeasurement = current;
  return pidOut;
}

void drivePeltier(float controlSignal) {
  int pwmVal = (int)abs(controlSignal);
  if (pwmVal > 255) pwmVal = 255;

  // Deadzone telafisi
  if (pwmVal > 0 && pwmVal < 50) pwmVal = 50;

  if (controlSignal > 0) { // ISITMA
    analogWrite(R_PWM, 0);
    analogWrite(L_PWM, pwmVal);
  } else { // SOĞUTMA
    analogWrite(R_PWM, pwmVal);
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

  // --- 3 AŞAMALI ZAMANLAMA MANTIĞI ---
  // Modulo operatörü (%) ile döngünün neresinde olduğumuzu buluyoruz
  unsigned long cyclePosition = currentMillis % totalCycleDuration;

  if (cyclePosition < stepDuration) {
    // 0 ile 100. saniye arası
    setpoint = temp1; // 95 Derece
  }
  else if (cyclePosition < (stepDuration * 2)) {
    // 100. ile 200. saniye arası
    setpoint = temp2; // 55 Derece
  }
  else {
    // 200. ile 300. saniye arası
    setpoint = temp3; // 75 Derece
  }

  // --- PID DÖNGÜSÜ ---
  if (runPID) {
    runPID = false;

    measurement = okuSicaklik();
    out = calculatePID(setpoint, measurement);
    drivePeltier(out);

    // Serial Plotter için çıktı
    Serial.print("Setpoint:"); Serial.print(setpoint);
    Serial.print(",");
    Serial.print("Sicaklik:"); Serial.print(measurement);
    Serial.print(",");
    Serial.print("Cikis:"); Serial.println(out / 5.0);
  }
}
