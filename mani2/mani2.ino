#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(7, 8);
const byte address[6] = "ARM1";

#define OUT_TR 2
#define OUT_DR 3
#define OUT_TL 4
#define OUT_DL 5

struct Command {
  byte pin;
  char value[3];
};

Command cmd;

// Время окончания импульса для каждого выхода
unsigned long trEnd = 0;
unsigned long drEnd = 0;
unsigned long tlEnd = 0;
unsigned long dlEnd = 0;

void pulseOutput(byte pin, const char* name) {

  digitalWrite(pin, HIGH);

  unsigned long endTime = millis() + 1000;

  if (pin == OUT_TR) trEnd = endTime;
  if (pin == OUT_DR) drEnd = endTime;
  if (pin == OUT_TL) tlEnd = endTime;
  if (pin == OUT_DL) dlEnd = endTime;

  Serial.print("RECEIVED: D");
  Serial.print(pin);
  Serial.print(" = ");
  Serial.print(name);
  Serial.println(" -> HIGH 1 SEC");
}

void setup() {
  Serial.begin(115200);

  pinMode(OUT_TR, OUTPUT);
  pinMode(OUT_DR, OUTPUT);
  pinMode(OUT_TL, OUTPUT);
  pinMode(OUT_DL, OUTPUT);

  digitalWrite(OUT_TR, LOW);
  digitalWrite(OUT_DR, LOW);
  digitalWrite(OUT_TL, LOW);
  digitalWrite(OUT_DL, LOW);

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MAX);
  radio.startListening();

  Serial.println("NANO RX READY");
}

void loop() {

  // Получение команды
  if (radio.available()) {

    radio.read(&cmd, sizeof(cmd));

    if (cmd.pin == OUT_TR && strcmp(cmd.value, "TR") == 0) {
      pulseOutput(OUT_TR, "TR");
    }

    else if (cmd.pin == OUT_DR && strcmp(cmd.value, "DR") == 0) {
      pulseOutput(OUT_DR, "DR");
    }

    else if (cmd.pin == OUT_TL && strcmp(cmd.value, "TL") == 0) {
      pulseOutput(OUT_TL, "TL");
    }

    else if (cmd.pin == OUT_DL && strcmp(cmd.value, "DL") == 0) {
      pulseOutput(OUT_DL, "DL");
    }
  }

  // Проверяем окончание импульсов
  unsigned long now = millis();

  if (trEnd != 0 && now >= trEnd) {
    digitalWrite(OUT_TR, LOW);
    trEnd = 0;
    Serial.println("D2 = TR -> LOW");
  }

  if (drEnd != 0 && now >= drEnd) {
    digitalWrite(OUT_DR, LOW);
    drEnd = 0;
    Serial.println("D3 = DR -> LOW");
  }

  if (tlEnd != 0 && now >= tlEnd) {
    digitalWrite(OUT_TL, LOW);
    tlEnd = 0;
    Serial.println("D4 = TL -> LOW");
  }

  if (dlEnd != 0 && now >= dlEnd) {
    digitalWrite(OUT_DL, LOW);
    dlEnd = 0;
    Serial.println("D5 = DL -> LOW");
  }
}