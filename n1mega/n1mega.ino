#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <BH1750.h>

#define DHTPIN 24
#define DHTTYPE DHT22
#define DS_PIN 26
#define TURBIDITY_PIN A0

DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(DS_PIN);
DallasTemperature waterSensor(&oneWire);

BH1750 lightMeter;

unsigned long timer = 0;

int pm25 = 0;
int pm10 = 0;
int co2ppm = 0;

byte co2_request[9] = {
  0xFF, 0x01, 0x86,
  0, 0, 0, 0, 0, 0x79
};

// PMS3003
void readPMS() {

  while (Serial2.available() >= 32) {

    if (Serial2.read() == 0x42) {

      if (Serial2.read() == 0x4D) {

        byte buffer[30];

        for (int i = 0; i < 30; i++) {
          buffer[i] = Serial2.read();
        }

        pm25 = (buffer[4] << 8) | buffer[5];
        pm10 = (buffer[6] << 8) | buffer[7];
      }
    }
  }
}

// MH-Z19C
int readCO2() {

  Serial3.write(co2_request, 9);
  delay(50);

  byte response[9];

  if (Serial3.readBytes(response, 9) == 9) {
    return response[2] * 256 + response[3];
  }

  return 0;
}

void setup() {

  Serial.begin(9600);
  Serial1.begin(9600);
  Serial2.begin(9600);
  Serial3.begin(9600);

  dht.begin();
  waterSensor.begin();

  // 🔥 LIGHT SENSOR
  Wire.begin();
  lightMeter.begin();
}

void loop() {

  readPMS();

  if (millis() - timer >= 2000) {

    timer = millis();

    float airTemp = dht.readTemperature();
    float hum = dht.readHumidity();

    waterSensor.requestTemperatures();
    float waterTemp = waterSensor.getTempCByIndex(0);

    int turbidity = analogRead(TURBIDITY_PIN);

    co2ppm = readCO2();

    // 🔥 LIGHT (NEW)
    float lux = lightMeter.readLightLevel();

    if (!isnan(airTemp) && !isnan(hum)) {

      // отправка ESP32 (CSV как раньше)
      Serial1.print(airTemp); Serial1.print(",");
      Serial1.print(hum);     Serial1.print(",");
      Serial1.print(waterTemp); Serial1.print(",");
      Serial1.print(turbidity); Serial1.print(",");
      Serial1.print(pm25); Serial1.print(",");
      Serial1.print(pm10); Serial1.print(",");
      Serial1.print(co2ppm); Serial1.print(",");
      Serial1.println(lux);   // 🔥 ДОБАВИЛИ СВЕТ

      // монитор
      Serial.print("SEND: ");
      Serial.print(airTemp); Serial.print(",");
      Serial.print(hum); Serial.print(",");
      Serial.print(waterTemp); Serial.print(",");
      Serial.print(turbidity); Serial.print(",");
      Serial.print(pm25); Serial.print(",");
      Serial.print(pm10); Serial.print(",");
      Serial.print(co2ppm); Serial.print(",");
      Serial.println(lux);
    }
  }
}