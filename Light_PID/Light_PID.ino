#include <popx2.h>
#define DIR1 5
#define PWM1 6
#define DIR2 4
#define PWM2 7
int sensorValue[7] = {0, 0, 0, 0};
int minRead[7] = {160, 170, 180, 180};
int maxRead[7] = {860, 950, 950, 890};
int last_value = 0;
int lastError = 0;
int PreviousAngle = 90;
void setup() {
  intitial();
  glcdClear();
  Serial.begin(9600);
  servo(1, 90);
//  displayValue(1000);
//  monitorSensor();
//  TimePID(0, 0, 0, 0);
  sw_ok_press();

}

void loop() {
  //Serial.println(ReadLine());
  ao();
}
void intitial() {
  for (int pins = 4; pins <= 7; pins++) {
    pinMode(pins, OUTPUT);
    digitalWrite(pins, LOW);
  }
}

void motor1(int speed1) {
  bool dir = ( speed1 < 0 ? 1 : 0);
  digitalWrite(DIR1, dir);
  analogWrite(PWM1, abs(speed1));
}

void motor2(int speed2) {
  bool dir = ( speed2 < 0 ? 1 : 0);
  digitalWrite(DIR2 , dir);
  analogWrite(PWM2, abs(speed2));
}

void motorControl(int speed1, int speed2) {
  motor1(speed1);
  motor2(speed2);
}

void motorStop() {
  motorControl( 0, 0);
}
//////////////////////////////////////////////////////////////PID
void readline () {
  while (1) {
    for (int i = 0; i <= 6; i++) {
      Serial.print(i);
      Serial.print(":");
      Serial.println(analog(i));

    }
    delay(200);
  }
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
    for (int i = 0; i < 7; i++) {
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
  Serial.print("int maxValue[7] = {");
  for (i = 0; i < 7; i++) {
    Serial.print(readMax[i]);
    if (i != 6) Serial.print(",");
    else Serial.println("};");
  }
  Serial.print("int minValue[7] = {");
  for (i = 0; i < 7; i++) {
    Serial.print(readMin[i]);
    if (i != 6) Serial.print(",");
    else Serial.println("};");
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
void Read() {
  for (int i = 0; i <= 6; i++) {
    sensorValue[i] = analog(i);
  }
}

void readCarlib() {
  Read();
  for (int j = 0; j < 7; j++) {
    sensorValue[j] = map(sensorValue[j], minRead[j], maxRead[j], 0, 1000);
    sensorValue[j] = (sensorValue[j] < 0 ? 0 : sensorValue[j]);
    sensorValue[j] = (sensorValue[j] > 1000 ? 1000 : sensorValue[j]);
  }
}

int ReadLine() {
  readCarlib();
  char on_line = 0;
  unsigned long avg;
  unsigned int sum;
  avg = 0;
  sum = 0;
  for (int k = 0; k < 7; k++) {
    int Value;
    Value = sensorValue[k];
    Value = 1000 - Value;
    if (Value > 150) on_line = 1;
    if (Value > 70) {
      avg += (long)(Value) * (k * 1000);
      sum += Value;
    }
  }
  if (on_line == 0) {
    if (last_value < 3000) last_value = 0;
    else last_value = 6000;
  } 
  else {
    last_value = avg / sum;
  }
  return last_value;
}
void TrackPID(int BaseSpeed, float Kp, float Kd) {
  int Position = ReadLine();
  int error = Position - 3000;
  int PowerMotor = (Kp * error) + (Kd * (error - lastError));
  lastError = error;
  if (PowerMotor > BaseSpeed) {
    PowerMotor = BaseSpeed;
  }
  if (PowerMotor < 0 - BaseSpeed) {
    PowerMotor = 0 - BaseSpeed;
  }
  int LeftMotor = BaseSpeed + PowerMotor;
  int RightMotor = BaseSpeed - PowerMotor;
  if (LeftMotor >= 180) LeftMotor = 200;
  if (LeftMotor <= 0) LeftMotor = -120;
  if (RightMotor >= 180) RightMotor = 200;
  if (RightMotor <= 0) RightMotor = -120;
  motorControl(LeftMotor, RightMotor);
}
void TimePID(int BaseSpeed, float Kp, float Kd, int Time) {
  unsigned long Looper = millis();
  while (millis() - Looper <= Time) {
    int Position = ReadLine();
    int error = Position - 3000;
    int PowerMotor = (Kp * error) + (Kd * (error - lastError));
    lastError = error;
    if (PowerMotor > BaseSpeed) {
      PowerMotor = BaseSpeed;
    }
    if (PowerMotor < 0 - BaseSpeed) {
      PowerMotor = 0 - BaseSpeed;
    }
    int LeftMotor = BaseSpeed + PowerMotor;
    int RightMotor = BaseSpeed - PowerMotor;
    if (LeftMotor >= 180) LeftMotor = 200;
    if (LeftMotor <= 0) LeftMotor = -120;
    if (RightMotor >= 180) RightMotor = 200;
    if (RightMotor <= 0) RightMotor = -120;
    motorControl(LeftMotor, RightMotor);
  }
  ao();
}
/////////////////////////////////////////////////////////////////PID
void BackWardTimePID(int BaseSpeed, float Kp, float Kd, int Time) {
  unsigned long Looper = millis();
  while (millis() - Looper <= Time) {
    int Position = ReadLine();
    int error = Position - 3000;
    int PowerMotor = (Kp * error) + (Kd * (error - lastError));
    lastError = error;
    if (PowerMotor > BaseSpeed) {
      PowerMotor = BaseSpeed;
    }
    if (PowerMotor < 0 - BaseSpeed) {
      PowerMotor = 0 - BaseSpeed;
    }
    int LeftMotor = -BaseSpeed + PowerMotor;
    int RightMotor = -BaseSpeed - PowerMotor;
    if (LeftMotor >= 255) LeftMotor = 255;
    if (LeftMotor <= 0) LeftMotor = -120;
    if (RightMotor >= 255) RightMotor = 255;
    if (RightMotor <= 0) RightMotor = -120;
    motorControl(LeftMotor, RightMotor);
  }
  ao();
}
/////////////////////////////////////////////////////////////////PID
void DropPID(int BaseSpeed, float Kp, float Kd) {
  while (analogRead(0) > 500 || analogRead(1) > 500 || analogRead(2) > 500 || analogRead(3) > 500) {
    int Position = ReadLine();
    int error = Position - 3000;
    int PowerMotor = (Kp * error) + (Kd * (error - lastError));
    lastError = error;
    if (PowerMotor > BaseSpeed) {
      PowerMotor = BaseSpeed;
    }
    if (PowerMotor < 0 - BaseSpeed) {
      PowerMotor = 0 - BaseSpeed;
    }
    int LeftMotor = BaseSpeed + PowerMotor;
    int RightMotor = BaseSpeed - PowerMotor;
    if (LeftMotor >= 180) LeftMotor = 200;
    if (LeftMotor <= 0) LeftMotor = -120;
    if (RightMotor >= 180) RightMotor = 200;
    if (RightMotor <= 0) RightMotor = -120;
    motorControl(LeftMotor, RightMotor);
  }
  ao();
}
void PreRDropPID(int BaseSpeed, float Kp, float Kd) {
  while (analogRead(1) > 500 || analogRead(2) > 500 || analogRead(3) > 500) {
    int Position = ReadLine();
    int error = Position - 3000;
    int PowerMotor = (Kp * error) + (Kd * (error - lastError));
    lastError = error;
    if (PowerMotor > BaseSpeed) {
      PowerMotor = BaseSpeed;
    }
    if (PowerMotor < 0 - BaseSpeed) {
      PowerMotor = 0 - BaseSpeed;
    }
    int LeftMotor = BaseSpeed + PowerMotor;
    int RightMotor = BaseSpeed - PowerMotor;
    if (LeftMotor >= 180) LeftMotor = 200;
    if (LeftMotor <= 0) LeftMotor = -120;
    if (RightMotor >= 180) RightMotor = 200;
    if (RightMotor <= 0) RightMotor = -120;
    motorControl(LeftMotor, RightMotor);
  }
  ao();
}
void PreLDropPID(int BaseSpeed, float Kp, float Kd) {
  while (analogRead(0) > 500 || analogRead(1) > 500/* || analogRead(2) > 500*/) {
    int Position = ReadLine();
    int error = Position - 3000;
    int PowerMotor = (Kp * error) + (Kd * (error - lastError));
    lastError = error;
    if (PowerMotor > BaseSpeed) {
      PowerMotor = BaseSpeed;
    }
    if (PowerMotor < 0 - BaseSpeed) {
      PowerMotor = 0 - BaseSpeed;
    }
    int LeftMotor = BaseSpeed + PowerMotor;
    int RightMotor = BaseSpeed - PowerMotor;
    if (LeftMotor >= 180) LeftMotor = 200;
    if (LeftMotor <= 0) LeftMotor = -120;
    if (RightMotor >= 180) RightMotor = 200;
    if (RightMotor <= 0) RightMotor = -120;
    motorControl(LeftMotor, RightMotor);
  }
  ao();
}
void smthServo(int Angle, int Gap) {
  int smthAngle;
  if (PreviousAngle < Angle) {
    for (smthAngle = PreviousAngle; smthAngle <= Angle ; smthAngle++) {
      servo(1, smthAngle);
      delay(Gap);
    }
  }
  else if (PreviousAngle > Angle) {
    for (smthAngle = PreviousAngle; smthAngle >= Angle ; smthAngle--) {
      servo(1, smthAngle);
      delay(Gap);
    }
  }
  PreviousAngle = Angle;
}
void TurnRight() {
  motorControl(120, -120);
  delay(15);
  while (analogRead(3) > 450) {}
  ao();
  motorControl(50, -50);
  delay(5);
  while (analogRead(3) < 450) {}
  ao();
}
void TurnLeft() {
  motorControl(-120, 120);
  delay(30);
  while (analogRead(0) > 450) {}
  ao();
  motorControl(-50, 50);
  delay(5);
  while (analogRead(0) < 450) {}
  ao();
}
void ShortTurnRight() {
  motorControl(120, -120);
  delay(25);
  while (analogRead(2) > 450) {}
  ao();
  //  motorControl(50,-50);
  //  delay(5);
  //  while(analogRead(3) < 450){}
  //  ao();
}
void ShortTurnLeft() {
  motorControl(-120, 120);
  delay(15);
  while (analogRead(1) > 450) {}
  ao();
  //  motorControl(-50,50);
  //  delay(5);
  //  while(analogRead(0) < 450){}
  //  ao();
}
void CvShortTurnRight() {
  motorControl(120, -140);
  delay(15);
  while (analogRead(3) > 450) {}
  ao();
  //  motorControl(50,-50);
  //  delay(5);
  //  while(analogRead(3) < 450){}
  //  ao();
}
void CvShortTurnLeft() {
  motorControl(-120, 120);
  delay(15);
  while (analogRead(0) > 450) {}
  ao();
  motorControl(-50, 50);
  delay(5);
  while (analogRead(0) < 450) {}
  ao();
}
void VShortTurnRight() {
  motorControl(60, -160);
  delay(30);
  while (analogRead(3) > 450) {}
  ao();
  motorControl(40, -120);
  delay(30);
  while (analogRead(1) > 450) {}
  ao();
  //  motorControl(50,-50);
  //  delay(5);
  //  while(analogRead(3) < 450){}
  //  ao();
}
void VShortTurnLeft() {
  motorControl(-180, 40);
  delay(15);
  while (analogRead(0) > 450) {}
  ao();
  motorControl(-50, 50);
  delay(5);
  while (analogRead(0) < 450) {}
  ao();
}
void Drop() {
  smthServo(175, 5);
  smthServo(90, 5);
}
