#include <popx2.h>
#include <gp2d120.h>
#define senleft getdist(25)
#define senRight getdist(27)
#define senmid getdist(2)
int lasterrorL = 0, laterror_LEAYW_L = 0, laterror_LEAYW_R = 0, lasterrorR = 0 , last_error_r = 0 , last_error_l = 0;
#define DIR1 5
#define PWM1 6
#define DIR2 4
#define PWM2 7
bool chl , chr;
int k = 0;

void setup() {
  Serial.begin(9600);
  intitial();
  ao();
  delay(500);
  sound(800, 500);
  glcdClear();
}

void sadang() {
  if (k == 1) {
    glcd(0, 0, "runL");
  }
  else if (k == 2) {
    glcd(0, 0, "Hasen");
  }
  else if (k == 0) {
    glcd(0, 0, "runR");
  }

}


void loop() {
  k = knob(2);
  sadang();
  if (sw_ok() && k == 1) {
    delay(1000);
    runL();
  }
  else if (sw_ok() && k == 0) {
    delay(1000);
    runR();
  }
  else if (sw_ok() && k == 2) {
    Hasen();
  }
  else if (sw_1()) {
    delay(1000);
    play();
    //tracktime(700);
    ao();
  }

}


int TTL(int Time , int basespeed = 165 , float kp = 3.0, float kd = 2.0) {
  long long cur = millis();
  while (millis() - cur  <= Time ) {
    if (analog(2) > 180 ) {
      motorControl(80, -80);
    }
    else if (senleft >= 15 ) {
      leiywL(165, 2.5 , 3.0);
    }
    else {
      vhingPangL(basespeed , kp, kd);
    }
  }
}

int TSL(int basespeed = 165 , float kp = 3.0, float kd = 2.0) {
  int cnt =0;
  while (1) {
    if (analog(2) > 180 ) {
      cnt++;
      if(cnt>=5){
        ao();
//        Serial.println(analog(2) > 180);
        break;
      }
    }
    else if (senleft >= 15) {
      leiywL(165, 2.5 , 3.0);
      cnt=0;
    }
    else {
      vhingPangL(basespeed , kp, kd);
      cnt=0;
    }
  }
}
int TTR(int Time , int basespeed = 165 , float kp = 4.0, float kd = 4.8) {
  long long cur = millis();
  while (millis() - cur  <= Time ) {
    if (analog(2) > 180 ) {
      motorControl(-60, 60);
    }
    else if (senRight >= 15) {
      leiywR(165, 3.7 , 3.8);
    }
    else {
      vhingPangR(basespeed , kp, kd);
    }
  }
}

int TSR(int basespeed = 165 , float kp = 4.0, float kd = 4.8) {
  int cnt =0;
  while (1) {
    if (analog(2) > 180 ) {
      cnt++;
      if(cnt>=5){
        ao();
//        Serial.println(analog(2) > 180);
        break;
      }
    }
    else if (senRight >= 15) {
      leiywR(165, 3.7 , 3.8);
      cnt=0;
    }
    else {
      vhingPangR(basespeed , kp, kd);
      cnt=0;
    }
  }
}

int Test(int basespeed = 165 , float kp = 2.8, float kd = 3.2) {
  int cnt =0;
  while (1) {
    if (senRight >= 20) {
      cnt++;
      if(cnt>=5){
        ao();
        break;
      }
    }
    else {
      motorControl(150,150);
      cnt=0;
    }
  }
  while (1) {
    if (senRight <= 15) {
      cnt++;
      if(cnt>=5){
        ao();
        break;
      }
    }
    else {
      motorControl(150,150);
      cnt=0;
    }
  }
  ao();
}


void play() {
//////////////////////////////////////////////////////play///////////////////////////////////////////////////////////////////////////
TTL(2700);
TTR(3700);
  
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  ao();
}

void TA(int speedL ,int speedR){
  while(analog(2) > 180) motorControl(speedL,speedR);
}
void FMC(int speedL ,int speedR){
  int cnt =0;
  while (1) {
    if (analog(2) > 180 ) {
      cnt++;
      if(cnt>=5){
        ao();
        break;
      }
    }
    else {
      motorControl(speedL ,speedR);
      cnt=0;
    }
  }
}

void MCT(int speedL ,int speedR ,int Time){
  unsigned long cur = millis();
  while (millis() - cur  <= Time ) {
    motorControl(speedL ,speedR);
  }
}

void tracktime(int Time) {
  unsigned long cur = millis();
  while (millis() - cur  <= Time ) {
    if (analog(2) > 130) {
      motorControl(100, -100);
    }
    else {
      leiywL(160 , 1.0 , 2.0);
    }
  }
  ao();
}


void Hasen() {
  while (1) {
    glcd(0, 0, "L= %d    ", getdist(25));
    glcd(1, 0, "M= %d    ", analog(2));
    glcd(2, 0, "R= %d    ", getdist(27));
    delay(50);
  }
}


void runL() {
  while (1) {
    if (analog(2) > 180 ) {
      motorControl(80, -80);
    }
    else if (senleft >= 15 ) {
      leiywL(165, 2.5 , 3.0);
//      ao();
    }
    else {
      vhingPangL(165 , 3.0, 2.0);
    }
  }
}

void runR() {
  while (1) {
    if (analog(2) > 170 ) {
      motorControl(-60, 60);
    }
    else if (senRight >= 18) {
//      glcdFillScreen(GLCD_RED);
      leiywR(165, 3.7 , 3.8);
//      ao();
    }
    else {
//      glcdFillScreen(GLCD_BLUE);
      vhingPangR(165 , 4.0, 4.8);
    }
  }
}

void intitial() {

  for (int pins = 4 ; pins <= 7; pins++) {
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
  bool dir = (speed2 < 0 ? 1 : 0);
  digitalWrite(DIR2, dir);
  analogWrite(PWM2, abs(speed2));
}
void motorControl(int speed1, int speed2) {
  motor1(speed1);
  motor2(speed2);
}


void leiywL(int basespeed, float kp, float kd) {
  int posi = senleft;
  int error = 8 - posi ; int powermotor = (kp * error) + (kd * (error - laterror_LEAYW_L));
  laterror_LEAYW_L = error;
  if (powermotor > basespeed) {
    powermotor = basespeed;
  }
  if (powermotor < -basespeed) {
    powermotor = -basespeed;
  }
  int lorL = basespeed - powermotor;
  int lorR = basespeed + powermotor;
  if (lorL >= 200)lorL = 200;
  if (lorL <= 0)lorL = -80;
  if (lorR >= 200)lorR = 200;
  if (lorR <= 0)lorR = -80;
  motorControl(lorR, lorL);

}


void vhingPangL(int basespeed, float kp, float kd) {
  int posi = senleft;
  int error = 20 - posi ; int powermotor = (kp * error) + (kd * (error - lasterrorL));
  lasterrorL = error;
  if (powermotor > basespeed) {
    powermotor = basespeed;
  }
  if (powermotor < -basespeed) {
    powermotor = -basespeed;
  }
  int lorL = basespeed - powermotor;
  int lorR = basespeed + powermotor;
  if (lorL >= 255)lorL = 255;
  if (lorL <= 0)lorL = -150;
  if (lorR >= 255)lorR = 255;
  if (lorR <= 0)lorR = -150;
  motorControl(lorR, lorL);

}

void leiywR(int basespeed, float kp, float kd) {
  int posi = senRight;
  int error = 9 - posi ; int powermotor = (kp * error) + (kd * (error - laterror_LEAYW_R));
  laterror_LEAYW_R = error;
  if (powermotor > basespeed) {
    powermotor = basespeed;
  }
  if (powermotor < -basespeed) {
    powermotor = -basespeed;
  }
  int lorL = basespeed + powermotor;
  int lorR = basespeed - powermotor;
  if (lorL >= 200)lorL = 200;
  if (lorL <= 0)lorL = -150;
  if (lorR >= 200)lorR = 200;
  if (lorR <= 0)lorR = -150;
  motorControl(lorR, lorL);

}


void vhingPangR(int basespeed, float kp, float kd) {
  int posi = senRight;
  int error = 8 - posi ; int powermotor = (kp * error) + (kd * (error - lasterrorR));
  lasterrorR = error;
  if (powermotor > basespeed) {
    powermotor = basespeed;
  }
  if (powermotor < -basespeed) {
    powermotor = -basespeed;
  }
  int lorL = basespeed + powermotor;
  int lorR = basespeed - powermotor;
  if (lorL >= 255)lorL = 255;
  if (lorL <= 0)lorL = -150;
  if (lorR >= 255)lorR = 255;
  if (lorR <= 0)lorR = -150;
  motorControl(lorR, lorL);

}

void turnOutWallR(int basespeed, float kp, float kd, int setpoint) {
  int posi = senmid;
  int error = posi - setpoint;
  int powermotor = (kp * error) + (kd * (error - last_error_r));
  lasterrorR = error;
  if (powermotor > basespeed) {
    powermotor = basespeed;
  }
  if (powermotor < -basespeed) {
    powermotor = -basespeed;
  }

  int lorR = basespeed - powermotor;
  int lorL = -(basespeed - powermotor);

  motorControl(lorR, lorL);
}
