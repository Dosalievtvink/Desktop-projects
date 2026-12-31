#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>


const char* ssid = "ABK";
const char* password = "88888888";


const char* mqtt_server =
  "dc33ca377c5a4e7cb12e9d42a8ca7961.s1.eu.hivemq.cloud";


const int mqtt_port = 8883;


const char* mqtt_user = "bioreactor";
const char* mqtt_pass = "Dosaliev2008";



WiFiClientSecure espClient;

PubSubClient client(espClient);



// Mega связь

HardwareSerial megaSerial(2);



String megaData = "";





void setup() {


  Serial.begin(115200);



  // RX16 TX17

  megaSerial.begin(
    9600,
    SERIAL_8N1,
    16,
    17);



  espClient.setInsecure();



  WiFi.begin(
    ssid,
    password);



  while (WiFi.status() != WL_CONNECTED) {


    delay(500);

    Serial.print(".");
  }



  Serial.println();


  Serial.println("WiFi OK");



  client.setServer(
    mqtt_server,
    mqtt_port);
}




void mqttConnect() {


  while (!client.connected()) {


    Serial.print("MQTT...");


    if (client.connect(
          "ESP32_N1",
          mqtt_user,
          mqtt_pass)) {


      Serial.println("OK");


    } else {


      Serial.println("FAIL");


      delay(3000);
    }
  }
}








void loop() {



  if (!client.connected()) {

    mqttConnect();
  }


  client.loop();




  static unsigned long timer = 0;



  if (millis() - timer >= 2000) {


    timer = millis();



    if (megaSerial.available()) {


      megaData =
        megaSerial.readStringUntil('\n');
    }





    Serial.print("MEGA: ");

    Serial.println(megaData);





    if (megaData.length() > 5) {



      client.publish(
        "bioreactor/data",
        megaData.c_str());



      Serial.print("MQTT: ");

      Serial.println(megaData);
    }
  }
}