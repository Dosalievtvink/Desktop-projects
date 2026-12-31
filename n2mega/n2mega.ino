#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>
#include <Fonts/FreeSans9pt7b.h>

MCUFRIEND_kbv tft;
String data = "";

// COLORS
#define BLACK 0x0000
#define WHITE 0xFFFF
#define AIR 0x07E0         // green
#define HUM 0x07FF         // blue
#define CO2C 0xAFE5        // light green
#define WATER 0x001F       // blue
#define WATER_TEMP 0xFD20  // orange
#define DUST 0x780F        // purple
#define RED 0xF800

void setup() {

  Serial.begin(9600);
  Serial3.begin(9600);

  uint16_t ID = tft.readID();
  tft.begin(ID);
  tft.setRotation(3);

  tft.fillScreen(BLACK);

  tft.setTextSize(2);
  tft.setTextColor(AIR);
  tft.setCursor(10, 0);
  tft.println("BIO REACTOR");
  
}

void loop() {

  if (Serial3.available()) {

    data = Serial3.readStringUntil('\n');

    int a = data.indexOf(',');
    int b = data.indexOf(',', a + 1);
    int c = data.indexOf(',', b + 1);
    int d = data.indexOf(',', c + 1);
    int e = data.indexOf(',', d + 1);
    int f = data.indexOf(',', e + 1);

    if (a > 0 && b > 0 && c > 0 && d > 0 && e > 0 && f > 0) {

      String air = data.substring(0, a);
      String hum = data.substring(a + 1, b);
      String water = data.substring(b + 1, c);
      String turb = data.substring(c + 1, d);
      String pm25 = data.substring(d + 1, e);
      String pm10 = data.substring(e + 1, f);
      String co2 = data.substring(f + 1);

      tft.fillRect(0, 40, 480, 280, BLACK);

      tft.setTextSize(2);

      // AIR
      tft.setTextColor(AIR);
      tft.setCursor(10, 20);
      tft.print("TEMP VOZDUHA: ");
      tft.print(air);
      tft.println(" C");

      // HUMIDITY
      tft.setTextColor(HUM);
      tft.setCursor(10, 40);
      tft.print("VLAJNOST: ");
      tft.print(hum);
      tft.println(" %");

      // CO2
      tft.setTextColor(CO2C);
      tft.setCursor(10, 60);
      tft.print("CO2: ");
      tft.print(co2);
      tft.println(" ppm");

      int co2Value = co2.toInt();

      tft.setCursor(280, 60);

      if (co2Value < 800) {
        tft.println("SVIJEJ VOZDUH");
      } else if (co2Value < 1200) {
        tft.println("NORMA");
      } else if (co2Value < 2000) {
        tft.println("DUSHNO");
      } else {
        tft.println("PLOHO");
      }

      // AIR QUALITY
      tft.setTextColor(DUST);
      tft.setCursor(10, 80);
      tft.println("KACH VOZDUHA");

      // PM2.5
      int pm25Value = pm25.toInt();

      tft.setCursor(10, 100);

      if (pm25Value <= 12) {
        tft.println("CHISTIY");
      } else if (pm25Value <= 35) {
        tft.println("NORMA");
      } else if (pm25Value <= 55) {
        tft.println("PLOHO");
      } else {
        tft.println("OPASNO");
      }

      tft.setCursor(10, 160);
      tft.print("PM2.5: ");
      tft.print(pm25Value);
      tft.println(" ug/m3");

      // PM10
      int pm10Value = pm10.toInt();

      tft.setCursor(10, 120);
      tft.print("PM10: ");
      tft.print(pm10Value);
      tft.println(" ug/m3");

      tft.setCursor(10, 140);

      if (pm10Value <= 50) {
        tft.println("CHISTIY");
      } else if (pm10Value <= 100) {
        tft.println("NORMA");
      } else if (pm10Value <= 150) {
        tft.println("PLOHO");
      } else {
        tft.println("OPASNO");
      }

      // WATER TEMP
      tft.setTextColor(WATER_TEMP);
      tft.setCursor(10, 180);
      tft.print("TEMP VODY: ");
      tft.print(water);
      tft.println(" C");

      // TURBIDITY
      tft.setTextColor(WATER);
      tft.setCursor(10, 200);

      int turbValue = turb.toInt();
      int turbPercent = map(turbValue, 0, 4095, 0, 100);

      tft.print("MUTNOST VODY: ");
      tft.print(turbPercent);
      tft.println(" %");

      tft.setCursor(10, 220);

      if (turbPercent < 20) {
        tft.println("CHISTAYA");
      } else if (turbPercent < 50) {
        tft.println("NORMA");
      } else if (turbPercent < 80) {
        tft.println("MUTNAYA");
      } else {
        tft.println("OCHEN MUTNAYA");
      }
      int lux = data.substring(f + 1).toInt();
      // ===== LIGHT STATUS =====
      tft.setCursor(10, 250);
      tft.setTextColor(WHITE);
      tft.print("LIGHT: ");
      tft.print(lux);
      tft.print(" lx  ");

      tft.setCursor(10, 270);

      if (lux < 200) {
        tft.fillCircle(420, 260, 10, RED);
        tft.print("DARK");
      } else if (lux < 1000) {
        tft.fillCircle(420, 260, 10, 0xFFE0);  // yellow
        tft.print("NORMAL");
      } else {
        tft.fillCircle(420, 260, 10, AIR);
        tft.print("BRIGHT");
      }
    }
  }
}