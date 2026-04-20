#include <SoftwareSerial.h>

#define SENSOR_PIN 2
#define RELAY_PIN 8

SoftwareSerial gsm(10, 11); // RX, TX

bool waterDetected = false;

void setup() {
  pinMode(SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, LOW); // Valve OFF initially

  Serial.begin(9600);
  gsm.begin(9600);

  Serial.println("System Ready...");
}

void loop() {
  
  int sensorValue = digitalRead(SENSOR_PIN);

  // Water detected
  if (sensorValue == HIGH && waterDetected == false) {
    
    Serial.println("Water Detected!");
    
    sendSMS("Corporation water is coming!");
    
    digitalWrite(RELAY_PIN, HIGH); // Open valve (optional)
    
    waterDetected = true;
  }

  // No water
  if (sensorValue == LOW) {
    waterDetected = false;
    digitalWrite(RELAY_PIN, LOW); // Close valve
  }
}

void sendSMS(String message) {
  gsm.println("AT+CMGF=1");    // Set SMS mode
  delay(1000);

  gsm.println("AT+CMGS=\"+91XXXXXXXXXX\""); // Replace with your number
  delay(1000);

  gsm.println(message);
  delay(100);

  gsm.write(26); // CTRL+Z to send SMS
  delay(3000);

  Serial.println("SMS Sent");
}
