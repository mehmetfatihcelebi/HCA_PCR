#include <Arduino.h>

// ================== AYARLAR ==================
#define STEP_DURATION_SEC 10
#define TIMER_LIMIT (STEP_DURATION_SEC * 2)

// PWM Dizileri
int heatSteps[] = {0, 51, 102, 153, 200};
int coolSteps[] = {200, 153, 102, 51, 20};

// ================== PINLER ==================
int R_IS = 22; int L_IS = 23;
int R_EN = 24; int L_EN = 25;
int R_PWM = 9; int L_PWM = 10;

// ================== MODE TANIMI ==================
enum Mode {
  MODE_HEAT,
  MODE_COOL
};

volatile Mode currentMode = MODE_HEAT;

// ================== DEĞİŞKENLER ==================
volatile double sensor = 0.0;
volatile int currentPWM = 0;
volatile bool newDataReady = false;
volatile bool testFinished = false;

volatile int stepIndex = 0;
volatile int timeCounter = 0;

// ================== SICAKLIK OKUMA ==================
void okuSicaklik() {
  double toplam = 0.0;
  for (int i = 0; i < 10; i++) {
    int adc = analogRead(A0);
    double voltaj = adc * (5.0 / 1023.0);
    toplam += voltaj * 100.0;  // LM35 varsayımı
  }
  sensor = toplam / 10.0;
}

// ================== SETUP ==================
void setup() {
  pinMode(A0, INPUT);

  pinMode(R_IS, OUTPUT); pinMode(L_IS, OUTPUT);
  pinMode(R_EN, OUTPUT); pinMode(L_EN, OUTPUT);
  pinMode(R_PWM, OUTPUT); pinMode(L_PWM, OUTPUT);

  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  // Başlangıç yönü: Isıtma
  digitalWrite(R_IS, LOW);
  digitalWrite(L_IS, HIGH);

  Serial.begin(115200);

  // ========== TIMER1 (0.5 sn) ==========
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1  = 0;
  OCR1A  = 31249;
  TCCR1B |= (1 << WGM12);
  // ---------------------------------------------------------------------
  // NOT (Fırat): Aşağıdaki 5 satır (68-72) PDF'teki ekran görüntüsünde
  // KESİLDİĞİ için görünmüyordu. EK4/EK5'teki birebir aynı TIMER1
  // kurulumuna dayanarak en olası hâliyle yeniden yazıldı. Çalıştırmadan
  // önce kontrol et.
  TCCR1B |= (1 << CS12);      // 256 Prescaler
  TIMSK1 |= (1 << OCIE1A);    // Kesmeyi aktif et
  sei();
}
// ---------------------------------------------------------------------

// ================== TIMER ISR ==================
ISR(TIMER1_COMPA_vect) {
  if (testFinished) return;

  okuSicaklik();
  timeCounter++;

  // -------- ISITMA --------
  if (currentMode == MODE_HEAT) {

    digitalWrite(R_IS, LOW);
    digitalWrite(L_IS, HIGH);

    if (timeCounter >= TIMER_LIMIT) {
      stepIndex++;
      timeCounter = 0;
    }

    // Tüm ısıtma adımları bittiğinde soğutma moduna geç
    if (stepIndex >= 5) {
      currentMode = MODE_COOL;
      stepIndex = 0;
      timeCounter = 0;
      currentPWM = 0;
    } else {
      currentPWM = heatSteps[stepIndex];
    }
  }

  // -------- SOĞUTMA --------
  else if (currentMode == MODE_COOL) {

    digitalWrite(R_IS, HIGH);
    digitalWrite(L_IS, LOW);

    if (timeCounter >= TIMER_LIMIT) {
      stepIndex++;
      timeCounter = 0;
    }

    if (stepIndex >= 5) {
      testFinished = true;
      currentPWM = 0;
    } else {
      currentPWM = coolSteps[stepIndex];
    }
  }

  // ================== PWM UYGULAMA ==================
  if (testFinished) {
    analogWrite(L_PWM, 0);
    analogWrite(R_PWM, 0);
  }
  else if (currentMode == MODE_HEAT) {
    // Isıtma → Akım bir yönde
    analogWrite(L_PWM, currentPWM);
    analogWrite(R_PWM, 0);
  }
  else if (currentMode == MODE_COOL) {
    // Soğutma → Akım ters yönde
    analogWrite(R_PWM, currentPWM);
    analogWrite(L_PWM, 0);
  }

  newDataReady = true;
}

// ================== LOOP ==================
void loop() {
  if (newDataReady) {
    newDataReady = false;

    if (testFinished) {
      Serial.println("SON");
      while (1);
    }

    Serial.print(currentPWM);
    Serial.print(",");
    Serial.print(sensor);
    Serial.print(",");

    if (currentMode == MODE_HEAT) Serial.println("HEAT");
    else Serial.println("COOL");
  }
}
