#define BLYNK_TEMPLATE_ID "TMPL6p60QQuKO"
#define BLYNK_TEMPLATE_NAME "fully function car"
#define BLYNK_AUTH_TOKEN "sometoken"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// ใส่โทเค็น Blynk ของคุณและข้อมูล WiFi
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "KL_Villa2_2.4G";
char pass[] = "5687862020";

// กำหนด Ultrasonic sensor
const int trigPin = 16;
const int echoPin = 17;
long duration;
int distance;

// กำหนดพินควบคุมมอเตอร์
const int motorPin1 = 14; // IN1 บนตัวขับมอเตอร์
const int motorPin2 = 27; // IN2 บนตัวขับมอเตอร์
const int motorPin3 = 26; // IN3 บนตัวขับมอเตอร์
const int motorPin4 = 25; // IN4 บนตัวขับมอเตอร์
const int enA = 33;       // ENA บนตัวขับมอเตอร์
const int enB = 32;       // ENB บนตัวขับมอเตอร์

const int speed = 100;    // ความเร็วของมอเตอร์ (0-255), ปรับตามความต้องการ

int sensorLeft = 18;
int sensorRight = 19;
int val1 = 0;
int val2 = 0;

void forward() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, HIGH);
}

void stopMotor() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, LOW);
  Blynk.virtualWrite(V1, 0);
  Blynk.virtualWrite(V2, 0);
  Blynk.virtualWrite(V3, 0);
  Blynk.virtualWrite(V4, 0);
}

void left() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, HIGH);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin4, LOW);
}

void right() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, HIGH);
}

void backward() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin3, HIGH);
  digitalWrite(motorPin4, LOW);
}



BLYNK_WRITE(V1) {
  int value = param.asInt();
  if (value == 1) {
    forward();
  } else {
    stopMotor();
  }
}

BLYNK_WRITE(V2) {
  int value = param.asInt();
  if (value == 1) {
    stopMotor();
  }
}

BLYNK_WRITE(V3) {
  int value = param.asInt();
  if (value == 1) {
    left();
  } else {
    stopMotor();
  }
}

BLYNK_WRITE(V4) {
  int value = param.asInt();
  if (value == 1) {
    right();
  } else {
    stopMotor();
  }
}

BLYNK_WRITE(V5) {
  int value = param.asInt();
  if (value == 1) {
    if (val1 == 0 && val2 == 0){
      forward();
    }
    else if (val1 == 1 && val2 == 0){
      left();
    }
    else if (val1 == 0 && val2 == 1){
      right();
    }
    else{
      stopMotor();
    }
  } else {
    stopMotor();
  }
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);

  analogWrite(enA, speed); // ตั้งค่าความเร็วของมอเตอร์
  analogWrite(enB, speed); // ตั้งค่าความเร็วของมอเตอร์

  stopMotor();

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(sensorLeft, INPUT);
  pinMode(sensorRight, INPUT);
}

void loop() {
  val1 = digitalRead(sensorLeft);
  val2 = digitalRead(sensorRight);
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034/2;

  //Serial.print("Distance: ");
  //Serial.print(distance);
  //Serial.println(" cm");
  //delay(500);

  if (distance < 25){
    backward();
    delay(1000);
    stopMotor();
  }
  
  
  Blynk.run();
}
