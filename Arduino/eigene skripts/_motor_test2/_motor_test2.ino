#include <MyMotor.h>


int dutyCycle = 200;


//in fahrtrichtung R / L
MyMotor mRight = MyMotor("Motor Right Wheel", 27, 26, 14, 0, 30000, 8);

//MyMotor mLeft = MyMotor("Motor Left Wheel", 25, 33, 32, 0, 30000, 8); //15 statt 32

void setup() {
  mRight.start();
  
  Serial.begin(115200);
}

void loop() {
  
  // Move the DC motor forward at maximum speed
//  mRight.setDutyCycle(100);
mRight.setDutyCycle(255);
  mRight.forward();

  delay(2000);
//
//
//  
//  // Stop the DC motor
//  mRight.stopMotor();
//  delay(2000);
//
//  
//  // Move DC motor backwards at maximum speed
//  mRight.backwards();
//  delay(2000);
//
//
//  // Stop the DC motor
//  mRight.stopMotor();
//  delay(2000);

//  // Move DC motor forward with increasing speed
//  Serial.println("Decreasing speed:");
//  mRight.forward();
//  dutyCycle  = 100;
//  while (dutyCycle<=255){
//    Serial.println(String(dutyCycle));
//    mRight.setDutyCycle(dutyCycle);
//    dutyCycle = dutyCycle +5;
//    delay(500);
//  }


//  // Stop the DC motor
//  mRight.stopMotor();
//  delay(2000);

//  mRight.forward();
//  delay(2000);
  
}
