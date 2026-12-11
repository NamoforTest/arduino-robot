#include <popx2.h>
#include <Wire.h>
//#include <MPU6050.h>
#define NUMSENSOR   9
#define MAXVALUE    2500
#define EMITTER_PIN   -1
#define Base 30

#define PwmB 7
#define DirB 4
#define PwmA 6
#define DirA 5

#define STOP {MC(0, 0);}
#define BT {MC(160, 160); delay(50);}
int Error;
int Last_Error;
int Error_Sum;
int last_value = 0;
int batter = 0;

//int sensorPin[NUMSENSOR] = { 16, 30, 29, 28, 27, 26, 25, 24, 18};
int sensorPin[NUMSENSOR] = { 24, 25, 26, 27, 28, 29, 30, 19, 17};

int maxValue[9] = {2500,2500,2500,2500,2500,2500,2500,2500,2500};
int minValue[9] = {990,732,648,648,609,615,687,777,1032};


//int maxValue[9] = {2500,2500,2500,2500,2500,2500,2500,2500,2500};
//int minValue[9] = {912,648,567,567,567,567,606,690,870};





unsigned int sensorValues[9];
unsigned char i, j;

unsigned int Position = 0;
int leftPower, rightPower;
int error, last_error;
int PIDValue;

void setup() {
  Wire.begin();
  Serial.begin(9600);
  /////////////////////////////main////////////////////////
  initRobot();
  glcdClear();
  pinMode(18, OUTPUT);
  digitalWrite(18,HIGH);
//  MC(100,100);delay(1000);
//  PT(100, 0.05, 0.5, 500);
//  PT(140, 0.04, 0.4, 200);
//  PT(160, 0.04, 0.4, 200);
//  PT(160, 0.040, 0.32, 5000);
//  PT(200, 0.042, 0.34, 5000);
//  PCC(220, 0.052, 0.35);
//  Read();
//  displayValue(800);
//  monitorSensor();
//  displayV();
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  
}

void loop() {
  sw_OK_press();
  delay(500);
//  playtest();
  realtest();
  
  STOP

}
//กรอบ PT(160, 0.020, 0.16, 400-100ลดทีละร้อย);
//MC(140,20); delay(270); ข้าม 1 ช่อง
//MC(140,75); delay(370); ข้าม 2 ช่อง

void realtest(){
  for(int i=0;i<=10;i++){
    MC(50+(i*5),50+(i*5));
    delay(12);
  }
  PCC(100, 0.020, 0.16);
  L2();
  for(int i=0;i<=135;i++){
    PT(120+(i), 0.020, 0.16, 1);
  }
  PT2(255, 0.035, 0.28, 220);
  for(int i=0;i<=135;i++){
    PT(255-(i), 0.020, 0.16, 1);
  }
  PCC(120, 0.020, 0.16);
  R();
  
  for(int i=0;i<=155;i++){
    PT(100+(i), 0.020, 0.16, 1);
  }
  PT2(255, 0.035, 0.28, 180);
  for(int i=0;i<=135;i++){
    PT(255-(i), 0.020, 0.16, 1);
  }
  PCC(100, 0.020, 0.16);
  
  L2();
  PT(100, 0.020, 0.16, 400);
  PCC(100, 0.020, 0.16);
    R2();
    MC(110,110);delay(110);
    MC(20, 120); delay(100);
    readLine(220, 50);
    while (sensorValues[3] < 200) {
      MC(20, 120);
      readLine(220, 50);
    }
  PCC(100, 0.015, 0.12);
  PCC(120, 0.015, 0.12);
  PCC(140, 0.015, 0.12);
  PCC(140, 0.015, 0.12);
  PCC(120, 0.015, 0.12);
  L2();
//  PT(100, 0.015, 0.12, 100);
  MC(80,80);delay(150);

  PT(120, 0.020, 0.16, 100);
  PT(160, 0.020, 0.16, 50);
  PT(140, 0.020, 0.16, 100);
  PT(120, 0.020, 0.16, 100);
  PT(85, 0.019, 0.08, 500);
  PTA(150);
  PTA2(4450);
  PT(140, 0.020, 0.16, 320);
  PTA2(5350);
  PT(85, 0.015, 0.08, 700);
  
  PT(160, 0.025, 0.20, 40);
  PT(190, 0.030, 0.24, 50);
  PT2(210, 0.030, 0.24, 50);
  PT2(250, 0.035, 0.28, 150);
  PT2(210, 0.030, 0.24, 50);
  PT(190, 0.030, 0.24, 50);
  PCC(160, 0.035, 0.28);
  PT(140, 0.020, 0.16, 100);
  for(int i=0;i<=12;i++){
    MC(140-(i*5),140-(i*5));
    delay(20);
  }
  
  
  
}


void MC(int motorL, int motorR) {
  if (motorL >= 0) {
    digitalWrite(DirA, LOW);
    analogWrite(PwmA, motorL);
  }
  else {
    digitalWrite(DirA, HIGH);
    motorL = motorL * -1;
    analogWrite(PwmA, motorL);
  }
  if (motorR >= 0) {
    digitalWrite(DirB, LOW);
    analogWrite(PwmB, motorR);
  }
  else {
    digitalWrite(DirB, HIGH);
    motorR = motorR * -1;
    analogWrite(PwmB, motorR);
  }
}



void initRobot(void) {
  Serial.begin(9600);
  pinMode(DirA, OUTPUT);
  pinMode(DirB, OUTPUT);
  pinMode(PwmA, OUTPUT);
  pinMode(PwmB, OUTPUT);
  glcdClear();
  beep();
}

void readPrivate() {
  int i;
  for (i = 0; i < NUMSENSOR; i++) {
    sensorValues[i] = MAXVALUE;
    digitalWrite(sensorPin[i], HIGH);
    pinMode(sensorPin[i], OUTPUT);
  }
  delayMicroseconds(10);
  for (i = 0; i < NUMSENSOR; i++) {
    pinMode(sensorPin[i], INPUT);
    digitalWrite(sensorPin[i], LOW);
  }
  unsigned long _startTime = micros();
  while (micros() - _startTime < MAXVALUE) {
    unsigned int time = micros() - _startTime;
    for (i = 0; i < NUMSENSOR; i++) {
      if (digitalRead(sensorPin[i]) == LOW && time < sensorValues[i]) sensorValues[i] = time;
    }
  }
}

void readCalibrated() {
  readPrivate();
  for ( i = 0; i < NUMSENSOR ; i++) {
    unsigned int calmin, calmax;
    unsigned int denominator;
    calmax = maxValue[i];
    calmin = minValue[i];
    denominator = calmax - calmin;
    signed int x = 0;
    if (denominator != 0)
      x = (((signed long)sensorValues[i]) - calmin) * 1000 / denominator;
    x = (x < 0 ? 0 : x);
    //x = x  / denominator;
    if (x > 1000) x = 1000;
    sensorValues[i] = x ;
  }
}

int readLine(int keep_track, int noise_threshold ) {
  unsigned char i, on_line = 0;
  unsigned long avg; // this is for the weighted total, which is long
  unsigned int sum; // this is for the denominator which is <= 64000
  static int last_value = 0; // assume initially that the line is left.
  readCalibrated();
  avg = 0;
  sum = 0;
  for (i = 0 ; i < NUMSENSOR ; i++) {
    int value = sensorValues[i];   //////cambio de flanco
    if (value > keep_track) {
      on_line = 1;
    }
    if (value > noise_threshold) { ///estaba en 50
      avg += (long)(value) * (i * 1000);
      sum += value;
    }
  }
  if (!on_line) {
    if (last_value < 4000)
      return 0;
    else
      return 8000;
  }
  last_value = avg / sum;
  return last_value;
}

void displayValue(int calibrateTime) {
  int readMin[9] = {0, 0, 0, 0, 0, 0, 0, 0 ,0};
  int readMax[9] = {0, 0, 0, 0, 0, 0, 0, 0 ,0};

  for (int sens = 0; sens <= (NUMSENSOR - 1) ; sens++) {
    readMin[sens] = 2500;
    readMax[sens] = 0;
  }
  Serial.println("Press A To Calibrate");
  sw_OK_press();
  Serial.println("Calibrating");
  for (int j = 0; j < calibrateTime; j++) {
    readPrivate();
    for (int i = 0; i < 9; i++) {
      // set the max we found THIS time
      if (j == 0 || readMax[i] < sensorValues[i])
        readMax[i] = sensorValues[i];
      // set the min we found THIS time
      if (j == 0 || readMin[i] > sensorValues[i])
        readMin[i] = sensorValues[i];
    }
    delay(2);
  }
  Serial.println("Calibrated");
  Serial.print("\n");
  Serial.print("int maxValue[9] = {");
  for (i = 0; i < 9; i++) {
    Serial.print(readMax[i]);
    if (i != 8) Serial.print(",");
    else Serial.println("};");
  }
  Serial.print("int minValue[9] = {");
  for (i = 0; i < 9; i++) {
    Serial.print(readMin[i]);
    if (i != 8) Serial.print(",");
    else Serial.println("};");
  }
}

void displayV() {
  int readMin[9] = {0, 0, 0, 0, 0, 0, 0, 0,0};
  int readMax[9] = {0, 0, 0, 0, 0, 0, 0, 0 ,0};

  for (int sens = 0; sens <= (NUMSENSOR - 1); sens++) {
    readMin[sens] = 2500;
    readMax[sens] = 0;
  }
  Serial.println("Press A To Calibrate");
  sw_OK_press();
  Serial.println("Calibrating");
  while (1) {
    readPrivate();
    for (int i = 0; i < 9; i++) {
      Serial.print(sensorValues[i]);
      Serial.print("\t");
    }
    Serial.println("");
    delay(2);
  }
}

void monitorSensor() {
  while (1) {
    Serial.print(readLine(200, 50)); Serial.print("\t");
    for (int k = 0; k < NUMSENSOR; k++) {
      Serial.print(sensorValues[k]); Serial.print("\t");
    }
    Serial.print("\n");
    delay(10);
  }
}

void stdPID(int BaseSpeed, float Kp, float Kd, int crossSpeed = 50) {
  Position = readLine(330, 50);
  if (sensorValues[0] > 900 && sensorValues[8] > 900) MC(BaseSpeed + crossSpeed, BaseSpeed + crossSpeed);
  else {
    int error = Position - 4000;
    PIDValue = (Kp * error) + (Kd * (error - last_error));
    last_error = error;
    if (PIDValue > BaseSpeed) PIDValue = BaseSpeed;
    if (PIDValue < -BaseSpeed) PIDValue = -BaseSpeed;
    leftPower = BaseSpeed + PIDValue;
    rightPower = BaseSpeed - PIDValue;
    if (leftPower >= 200) leftPower =  200;
    if (leftPower <= 0) leftPower = -120;
    if (rightPower >= 200) rightPower = 200;
    if (rightPower <= 0) rightPower = -120;
    MC(leftPower+batter, rightPower+batter);
    //    Serial.println(leftPower);
    //    Serial.println(rightPower);
    //    Serial.println("////////////////");
  }
}
///////////////////////////////////////
void stdPID2(int BaseSpeed, float Kp, float Kd, int crossSpeed = 10) {
  Position = readLine(330, 50);
  if (sensorValues[0] > 900 && sensorValues[8] > 900) MC(BaseSpeed + crossSpeed, BaseSpeed + crossSpeed);
  else {
    int error = Position - 4000;
    PIDValue = (Kp * error) + (Kd * (error - last_error));
    last_error = error;
    if (PIDValue > BaseSpeed) PIDValue = BaseSpeed;
    if (PIDValue < -BaseSpeed) PIDValue = -BaseSpeed;
    leftPower = BaseSpeed + PIDValue;
    rightPower = BaseSpeed - PIDValue;
    if (leftPower >= 255) leftPower =  255;
    if (leftPower <= 0) leftPower = -190;
    if (rightPower >= 255) rightPower = 255;
    if (rightPower <= 0) rightPower = -190;
    MC(leftPower+batter, rightPower+batter);
  }
}
void stdPID3(int BaseSpeed, float Kp, float Kd, int crossSpeed = 10) {
  Position = readLine(330, 50);
  if (sensorValues[0] > 900 && sensorValues[7] > 900) MC(BaseSpeed + crossSpeed, BaseSpeed + crossSpeed);
  else {
    int error = Position - 3500;
    PIDValue = (Kp * error) + (Kd * (error - last_error));
    last_error = error;

    leftPower = BaseSpeed + PIDValue;
    rightPower = BaseSpeed - PIDValue;
    if (leftPower >= 255) leftPower =  255;
    if (leftPower <= -255) leftPower = -255;
    if (rightPower >= 255) rightPower = 255;
    if (rightPower <= -255) rightPower = -255;
    MC(leftPower, rightPower);
  }
}
//////////////////////////////////////

void PT(int BaseSpeed, float Kp, float Kd, int Timer) {
  unsigned long LastTime = millis();
  LastTime = LastTime + Timer;
  while (millis() <=  LastTime) {
    stdPID(BaseSpeed, Kp, Kd);
  }
}
//////////////////////////////////////
void PT2(int BaseSpeed, float Kp, float Kd, int Timer) {
  unsigned long LastTime = millis();
  LastTime = LastTime + Timer;
  while (millis() <=  LastTime) {
    stdPID2(BaseSpeed, Kp, Kd);
  }
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////
void set(int BaseSpeed, float Kp, float Kd, int Timer) {
  unsigned long LastTime = millis();
  LastTime = LastTime + Timer;
  while (millis() <=  LastTime) {
    stdPID3(BaseSpeed, Kp, Kd);
  }
}
//////////////////////////////////////
void PCC(int BaseSpeed, float Kp, float Kd) {
  readLine(220, 50);
  while (sensorValues[1] < 500 || sensorValues[7] < 500) stdPID2(BaseSpeed, Kp, Kd);
  readLine(220, 50);
  while (sensorValues[0] > 500 || sensorValues[9] > 500) stdPID2(BaseSpeed, Kp, Kd);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PCCL(int BaseSpeed, float Kp, float Kd) {
  readLine(220, 50);
  while (sensorValues[1] < 500 ) stdPID(BaseSpeed, Kp, Kd);
  readLine(220, 50);
  while (sensorValues[0] > 500 ) stdPID(BaseSpeed, Kp, Kd);
}
///////////////////////////////////////////////////////////////////////////////////////////////////
void PCCR(int BaseSpeed, float Kp, float Kd) {
  readLine(220, 50);
  while ( sensorValues[7] < 500) stdPID(BaseSpeed, Kp, Kd);
  readLine(220, 50);
  while ( sensorValues[9] > 500) stdPID(BaseSpeed, Kp, Kd);
}
///////////////////////////////////////////////////////////////////////////////////////////////////
void PCCA(int BaseSpeed, float Kp, float Kd) {
  readLine(220, 50);
  while (sensorValues[1] < 500 && sensorValues[7] < 500) stdPID(BaseSpeed, Kp, Kd);
  readLine(220, 50);
  while (sensorValues[0] > 500 && sensorValues[9] > 500) stdPID(BaseSpeed, Kp, Kd);
}
////////////////////////////////////////////////////////////////////////////////////////////////////
void PidCC(int BaseSpeed, float Kp, float Kd, int Loop) {
  for (int i = 0; i < Loop; i++) {
    readLine(220, 50);
    while (sensorValues[0] < 500 || sensorValues[9] < 500) stdPID(BaseSpeed, Kp, Kd);
    readLine(220, 50);
    while (sensorValues[0] > 500 || sensorValues[9] > 500) stdPID(BaseSpeed, Kp, Kd);
  }
}

void L() {
  MC(30, 120); delay(100);
  readLine(220, 50);
  while (sensorValues[3] < 200) {
  MC(30, 120);
  readLine(220, 50);
  }
  STOP
}
void R() {
  MC(120, 30); delay(100);
  readLine(220, 50);
  while (sensorValues[5] < 200) {
  MC(120, 30);
  readLine(220, 50);
  }
  STOP
}
void L2() {
  MC(0, 120); delay(100);
  readLine(220, 50);
  while (sensorValues[3] < 200) {
    MC(0, 120);
    readLine(220, 50);
  }
  STOP
}
void R2() {
  MC(120, 0); delay(100);
  readLine(220, 50);
  while (sensorValues[5] < 200) {
    MC(120, 0);
    readLine(220, 50);
  }
  STOP
}
void PTA(int Timer){
  unsigned long LastTime = millis();
  int cnt = 0;
  LastTime = LastTime + Timer;
  while (millis() <=  LastTime) {
    if(readLine(220, 50) < 3800  || readLine(220, 50) > 4200 || sensorValues[7] > 900 || sensorValues[1] > 900){
      stdPID(85, 0.019, 0.08);
      cnt=0;
    }
    else {
      cnt++;
      stdPID2(140, 0.008, 0.08);
//      if(cnt>=15)stdPID2(160, 0.042, 0.34);
//      else if(cnt>=10)stdPID2(140, 0.040, 0.32);
//      else if(cnt>=5)stdPID2(120, 0.040, 0.32);
    }
  }
}

void PTA2(int Timer){
  unsigned long LastTime = millis();
  int cnt = 0;
  LastTime = LastTime + Timer;
  while (millis() <=  LastTime) {
    
      stdPID(69, 0.016, 0.05);
    
  }
}
void NR(){
  R2();
  MC(120,120);delay(100);
  L2();
}
  
void NL(){
  L2();
  MC(120,120);delay(100);
  MC(120, 35); delay(100);
  readLine(220, 50);
  while (sensorValues[5] < 200) {
    MC(120, 35);
    readLine(220, 50);
  }
}

void UR(){
  MC(140,0); delay(400);
  PT(120, 0.010, 0.08, 100);
  PCC(120, 0.020, 0.16);  
}
void UL(){
  MC(0,140); delay(400);
  PT(120, 0.010, 0.08, 100);
  PCC(120, 0.020, 0.16);
}
