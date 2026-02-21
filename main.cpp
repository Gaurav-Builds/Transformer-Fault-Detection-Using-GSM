#include <SoftwareSerial.h>

SoftwareSerial gsm(7, 8); // RX, TX

int tempSensor = A0;
float thresholdTemp = 50.0;

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
}

void loop() {
  int sensorValue = analogRead(tempSensor);
  float voltage = sensorValue * (5.0 / 1023.0);
  float temperature = voltage * 100;

  if (temperature > thresholdTemp) {
    sendSMS("ALERT: Transformer Overheated!");
    delay(10000);
  }

  delay(2000);
}

void sendSMS(String message) {
  gsm.println("AT+CMGF=1");
  delay(1000);
  gsm.println("AT+CMGS=\"+917876557896\"");
  delay(1000);
  gsm.println(message);
  delay(100);
  gsm.write(26);
}