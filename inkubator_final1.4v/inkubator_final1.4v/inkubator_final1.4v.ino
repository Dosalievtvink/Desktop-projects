void setup() {
  Serial.begin(115200);
}

void loop() {
  long sum = 0;

  for(int i=0; i<100; i++) {
    sum += analogRead(A0);
    delay(5);
  }

  Serial.println(sum / 100.0);
  delay(1000);
}