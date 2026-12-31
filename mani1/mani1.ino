#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(49, 53);
const byte address[6] = "ARM1";

#define LED_PIN 30

#define BTN_TR 2
#define BTN_DR 3
#define BTN_TL 4
#define BTN_DL 5

struct Command {
  byte pin;
  char value[3];
};

bool lastTR = HIGH;
bool lastDR = HIGH;
bool lastTL = HIGH;
bool lastDL = HIGH;

void sendCommand(byte pin, const char* value) {
  Command cmd;
  cmd.pin = pin;

  strncpy(cmd.value, value, 2);
  cmd.value[2] = '\0';

  bool success = radio.write(&cmd, sizeof(cmd));

  digitalWrite(LED_PIN, HIGH);
  delay(50);
  digitalWrite(LED_PIN, LOW);

  Serial.print("SEND: D");
  Serial.print(pin);
  Serial.print(" = ");
  Serial.print(value);

  if (success) {
    Serial.println(" SUCCESS");
  } else {
    Serial.println(" FAILED");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BTN_TR, INPUT_PULLUP);
  pinMode(BTN_DR, INPUT_PULLUP);
  pinMode(BTN_TL, INPUT_PULLUP);
  pinMode(BTN_DL, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MAX);
  radio.stopListening();

  Serial.println("MEGA TX READY");
}

void loop() {

  bool tr = digitalRead(BTN_TR);
  bool dr = digitalRead(BTN_DR);
  bool tl = digitalRead(BTN_TL);
  bool dl = digitalRead(BTN_DL);

  // Срабатывание только в момент нажатия
  if (lastTR == HIGH && tr == LOW) {
    sendCommand(2, "TR");
  }

  if (lastDR == HIGH && dr == LOW) {
    sendCommand(3, "DR");
  }

  if (lastTL == HIGH && tl == LOW) {
    sendCommand(4, "TL");
  }

  if (lastDL == HIGH && dl == LOW) {
    sendCommand(5, "DL");
  }

  lastTR = tr;
  lastDR = dr;
  lastTL = tl;
  lastDL = dl;

  delay(20);
}