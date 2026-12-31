#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>


const char* ssid = "ABK";
const char* password = "88888888";


const char* mqtt_server = "dc33ca377c5a4e7cb12e9d42a8ca7961.s1.eu.hivemq.cloud";

const int mqtt_port = 8883;


const char* mqtt_user = "bioreactor";
const char* mqtt_pass = "Dosaliev2008";



WiFiClientSecure espClient;

PubSubClient client(espClient);



void callback(char* topic, byte* payload, unsigned int length) {


  String data = "";


  for (int i = 0; i < length; i++) {

    data += (char)payload[i];
  }



  Serial.print("MQTT RX:");

  Serial.println(data);



  Serial1.println(data);
}




void setup() {


  Serial.begin(115200);


  // ESP32 TX GPIO17 -> Mega RX

  Serial1.begin(9600, SERIAL_8N1, 16, 17);



  espClient.setInsecure();



  WiFi.begin(ssid, password);


  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }


  Serial.println();

  Serial.println("WiFi OK");



  client.setServer(mqtt_server, mqtt_port);

  client.setCallback(callback);



  while (!client.connected()) {


    Serial.print("MQTT connecting...");


    if (client.connect("ESP32_N2", mqtt_user, mqtt_pass)) {


      Serial.println("OK");


      client.subscribe("bioreactor/data");


    } else {

      delay(3000);
    }
  }
}



void loop() {


  if (!client.connected()) {


    while (!client.connected()) {


      client.connect("ESP32_N2", mqtt_user, mqtt_pass);


      client.subscribe("bioreactor/data");
    }
  }


  client.loop();
}