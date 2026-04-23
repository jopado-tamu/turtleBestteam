#include <Arduino.h>
#include <TurtleReceiver.h>

//sensor stuff
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#define LED_PIN 4

NetController controller;

//Driver motor
const int IN1F = 26;
const int IN2F = 27;
const int IN3F = 32;
const int IN4F = 33;

//Spinning thing
const int IN1S = 16;
const int IN2S = 17;


Adafruit_MPU6050 mpu;

void setup() {
  pinMode(IN1F, OUTPUT);
  pinMode(IN2F, OUTPUT);
  pinMode(IN3F, OUTPUT);
  pinMode(IN4F, OUTPUT);

  pinMode(IN1S, OUTPUT);
  pinMode(IN2S, OUTPUT);
  Serial.begin(115200);

  //Sensor stuff
  pinMode(LED_PIN, OUTPUT);
  Wire.begin(); // SDA=21, SCL=22 by default on ESP32
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1){ 
      delay(10); 
      }
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.println("MPU6050 ready!");
}

void loop() {
    char input = Serial.read();

    if (input == '1') {
      // START motor
      digitalWrite(IN1S, LOW);
      digitalWrite(IN2S, HIGH);
      Serial.println("Motor ON");
    }
    if (input == '2') {
      // START motor
      digitalWrite(IN1S, HIGH);
      digitalWrite(IN2S, LOW);
    
      Serial.println("Motor ON");
    }
    else if (input == '0') {
      // STOP motor
      digitalWrite(IN1S, LOW);
      digitalWrite(IN2S, LOW);
      Serial.println("Motor OFF");
    }
  
  //sensor stuff
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Total acceleration magnitude
  float magnitude = sqrt(a.acceleration.x * a.acceleration.x +
                         a.acceleration.y * a.acceleration.y +
                         a.acceleration.z * a.acceleration.z);
  // 9.8 is gravity at rest, spike above ~15 means a shake
  if (magnitude > 25) {
    Serial.println("SHAKE DETECTED");
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(10);
  }
}