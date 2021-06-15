#include <lodepng.h>
#include <NewPing.h>

//own libraries:
#include <MyMotor.h>
#include <MapSystem.h>
#include <base64.h>

//----------------------------------------Variablen----------------------------------------


//----------Driving Motors----------
int dutyCycle = 200;

//in fahrtrichtung R / L
MyMotor mRight = MyMotor("Motor Right Wheel", 26, 27, 14, 0, 30000, 8);
MyMotor mLeft = MyMotor("Motor Left Wheel", 25, 33, 32, 0, 30000, 8);

//----------Ultrasonic Ranger----------
 
#define TRIGGER_PIN  21
#define ECHO_PIN     21
#define MAX_DISTANCE 400
 
NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
float distance;

//----------Map Algorithm----------

MapSystem mapSystem = MapSystem();



//----------------------------------------Setup and Loop----------------------------------------

void setup() {
  mRight.start();
  mLeft.start();
  
  
  Serial.begin(115200);

}

void loop() {
//  mLeft.setDutyCycle(255);
//   mRight.setDutyCycle(255);
//  mLeft.forward();
//  mRight.forward();

/*
  distance = sonar.ping_cm();
  
  // Send results to Serial Monitor
  Serial.print("Distance = ");
  if (distance >= 400 || distance <= 2) {
    Serial.println("Out of range");
  }
  else {
    Serial.print(distance);
    Serial.println(" cm");
    delay(500);
  }
  delay(500);
  */

/*
  mRight.setDutyCycle(180);
  mRight.forward();
  delay(1000);
   mRight.setDutyCycle(255);
  mRight.forward();
*/

  /*
  delay(1000);
  turnRight();
  delay(500);
  turnLeft();

  mRight.setDutyCycle(255);
  mRight.forward();
  driveForward(100);
  delay(3000);
  turnRight();
  delay(2000);
  turnLeft();
  delay(2000);
*/

  delay(1000);
  mapSystem.loadMap();

  delay(8000);
  
}

//----------------------------------------Driving Methods----------------------------------------

void driveForward(float speedInPercent){
  int resL = mLeft.getResolution();
  int resR = mRight.getResolution();
  if(resL!=resR){
    Serial.println("Warning! Resolutions of motor a and b should be the same.");
    return;
  }
  float nSpeed = round((speedInPercent/100.0))*resR*32 - 1;
  Serial.print("Speed: ");
  Serial.println(nSpeed);
  Serial.print("Resolution: ");
  Serial.println(resR);
  
  mRight.setDutyCycle(nSpeed);
  mLeft.setDutyCycle(nSpeed);
  
  mRight.forward();
  mLeft.forward();
}

void stopDriving(){
  mRight.stopMotor();
  mLeft.stopMotor();
}

void turnRight(){
  mRight.stopMotor();
  mLeft.forward();
}

void turnLeft(){
  mLeft.stopMotor();
  mRight.forward();
}
