#include <Servo.h>

Servo myServo;

const int potPin = A0;    // Средний контакт потенциометра на A0
const int servoPin = 6;   // Оранжевый/жёлтый сигнальный провод сервы на D6

void setup() {
  myServo.attach(servoPin);
}

void loop() {
  int val = analogRead(potPin);            // Читаем значение 0..1023
  int angle = map(val, 0, 1023, 0, 180);   // Переводим в угол 0..180 градусов
  myServo.write(angle);                    // Поворачиваем серву
  delay(15);                               // Небольшая пауза для плавности
}