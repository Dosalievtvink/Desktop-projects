#include <SPI.h>
#include <RF24.h>
#include <string.h>

// =====================================================
// 1. АППАРАТНЫЕ НАСТРОЙКИ И РАДИОМОДУЛЬ NRF24L01 (UNO R3)
// =====================================================
// На Arduino Uno R3: CE = D9, CSN = D10, MOSI = D11, MISO = D12, SCK = D13
RF24 radio(9, 10); 
const byte RADIO_ADDRESS[6] = "ARM1";

struct Command {
  byte pin;
  char value[3];
};

// Настройки радиоканала совпадают с передатчиком:
const byte RADIO_CHANNEL = 76; 
const rf24_datarate_e RADIO_DATARATE = RF24_1MBPS;

// =====================================================
// 2. РЕЛЕЙНЫЙ МОДУЛЬ (Active-LOW: LOW = ON, HIGH = OFF)
// =====================================================
const byte K14_PIN = 4;
const byte K15_PIN = 5;
const byte K16_PIN = 6;

void setRelay(byte pin, bool state) {
  digitalWrite(pin, state ? LOW : HIGH);
}

// =====================================================
// 3. УЛЬТРАЗВУКОВОЙ ДАТЧИК HC-SR04
// =====================================================
const byte TRIG_PIN = 7;
const byte ECHO_PIN = 8;
const float K15_DISTANCE_LIMIT_CM = 30.0f;
const unsigned long DISTANCE_MEASURE_INTERVAL_MS = 60UL; // Опрос каждые 60 мс

// =====================================================
// 4. ВРЕМЕННЫЕ ИНТЕРВАЛЫ (МС)
// =====================================================
const unsigned long K15_DURATION_MS = 6000UL;

// =====================================================
// 5. СОСТОЯНИЯ РЕЛЕ И ТАЙМЕРОВ
// =====================================================
// K14 (Переключение по DR)
bool k14State = false;

// K15 (Таймер 6 сек с паузой по препятствию)
bool k15TimerStarted = false;
bool k15TimerFinished = false;
bool k15State = false;
unsigned long k15ElapsedMs = 0;
unsigned long k15LastUpdate = 0;

bool obstacleNearK15 = false;
float distanceCM = -1.0f;
unsigned long lastDistanceMeasureTime = 0;

// K16 (Переключение по TL)
bool k16State = false;

// =====================================================
// 6. НАСТРОЙКА РАДИО
// =====================================================
void configureRadio() {
  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RADIO_DATARATE);
  radio.setPALevel(RF24_PA_MAX);
  radio.setAutoAck(true);
  radio.setRetries(5, 15);
}

// =====================================================
// 7. РАБОТА С ДАТЧИКОМ HC-SR04 (НЕБЛОКИРУЮЩАЯ)
// =====================================================
float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) {
    return -1.0f;
  }
  return duration * 0.0343f / 2.0f;
}

void updateDistance() {
  if (millis() - lastDistanceMeasureTime < DISTANCE_MEASURE_INTERVAL_MS) {
    return;
  }
  lastDistanceMeasureTime = millis();

  float measured = readDistanceCM();
  if (measured >= 0.0f) {
    distanceCM = measured;
    obstacleNearK15 = (distanceCM <= K15_DISTANCE_LIMIT_CM);
  }
}

// =====================================================
// 8. ЛОГИКА РЕЛЕ K15
// =====================================================
void startK15Timer() {
  if (k15TimerStarted && !k15TimerFinished) {
    Serial.println(F("K15: TIMER ALREADY ACTIVE"));
    return;
  }

  k15TimerStarted = true;
  k15TimerFinished = false;
  k15ElapsedMs = 0;
  k15LastUpdate = millis();
  k15State = false;

  setRelay(K15_PIN, false);
  Serial.println(F("K15: TIMER STARTED"));
}

void updateK15() {
  unsigned long now = millis();

  if (!k15TimerStarted || k15TimerFinished) {
    if (k15State) {
      k15State = false;
      setRelay(K15_PIN, false);
    }
    return;
  }

  if (k15State) {
    k15ElapsedMs += (now - k15LastUpdate);
  }
  k15LastUpdate = now;

  if (k15ElapsedMs >= K15_DURATION_MS) {
    k15ElapsedMs = K15_DURATION_MS;
    k15TimerFinished = true;
    k15State = false;
    setRelay(K15_PIN, false);
    Serial.println(F("K15: TIMER FINISHED (6 SEC ACTIVE)"));
    return;
  }

  if (obstacleNearK15) {
    if (k15State) {
      k15State = false;
      setRelay(K15_PIN, false);
      Serial.println(F("K15: PAUSED (OBSTACLE DETECTED)"));
    }
    return;
  }

  if (!k15State) {
    k15State = true;
    setRelay(K15_PIN, true);
    k15LastUpdate = now;
    Serial.println(F("K15: RESUMED / ACTIVE"));
  }
}

// =====================================================
// 9. ОБРАБОТКА ВХОДЯЩИХ КОМАНД
// =====================================================
void receiveCommands() {
  while (radio.available()) {
    Command cmd = {};
    radio.read(&cmd, sizeof(cmd));
    cmd.value[2] = '\0';

    Serial.print(F("RX: pin="));
    Serial.print(cmd.pin);
    Serial.print(F(", cmd="));
    Serial.println(cmd.value);

    // TR (Кнопка D2 передатчика): Без действия
    if (cmd.pin == 2 && strcmp(cmd.value, "TR") == 0) {
      Serial.println(F("TR RECEIVED (NO ACTION ASSIGNED)"));
    }
    // DR (Кнопка D3 передатчика): Переключение K14 (Пин D4)
    else if (cmd.pin == 3 && strcmp(cmd.value, "DR") == 0) {
      k14State = !k14State;
      setRelay(K14_PIN, k14State);
      Serial.print(F("K14 TOGGLED: "));
      Serial.println(k14State ? F("ON") : F("OFF"));
    }
    // TL (Кнопка D4 передатчика): Переключение K16 (Пин D6)
    else if (cmd.pin == 4 && strcmp(cmd.value, "TL") == 0) {
      k16State = !k16State;
      setRelay(K16_PIN, k16State);
      Serial.print(F("K16 TOGGLED: "));
      Serial.println(k16State ? F("ON") : F("OFF"));
    }
    // DL (Кнопка D5 передатчика): Запуск 6-сек таймера K15 (Пин D5)
    else if (cmd.pin == 5 && strcmp(cmd.value, "DL") == 0) {
      startK15Timer();
    }
  }
}

// =====================================================
// 10. ИНИЦИАЛИЗАЦИЯ (SETUP)
// =====================================================
void setup() {
  Serial.begin(115200);

  // Инициализация реле K14, K15, K16
  pinMode(K14_PIN, OUTPUT);
  pinMode(K15_PIN, OUTPUT);
  pinMode(K16_PIN, OUTPUT);

  setRelay(K14_PIN, false);
  setRelay(K15_PIN, false);
  setRelay(K16_PIN, false);

  // Датчик HC-SR04
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // Инициализация NRF24L01
  if (!radio.begin()) {
    Serial.println(F("ERROR: NRF24 HARDWARE INIT FAILED!"));
    while (true) {
      delay(100);
    }
  }

  configureRadio();
  radio.openReadingPipe(1, RADIO_ADDRESS);
  radio.startListening();

  Serial.println(F("========================================"));
  Serial.println(F("ARDUINO UNO R3 RECEIVER READY"));
  Serial.println(F("RADIO: CH 76 | 1 MBPS | ADDR: ARM1"));
  Serial.println(F("TR: NO ACTION ASSIGNED"));
  Serial.println(F("DR: TOGGLE K14 (D4)"));
  Serial.println(F("TL: TOGGLE K16 (D6)"));
  Serial.println(F("DL: K15 TIMER (D5) WITH HC-SR04 PAUSE"));
  Serial.println(F("========================================"));
}

// =====================================================
// 11. ОСНОВНОЙ ЦИКЛ (LOOP)
// =====================================================
void loop() {
  receiveCommands();
  updateDistance();
  updateK15();
}