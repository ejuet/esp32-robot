#include "Arduino.h"
#include <MyMotor.h>
#include "lodepng.h"

    MyMotor::MyMotor(String _motorName, int _pin1, int _pin2, int _enablePin, int _pwmChannel, int _freq,  int _resolution){
      
	  motorName = _motorName;
      pin1 = _pin1;
      pin2 = _pin2;
      enablePin = _enablePin;

      //between 0 and 15:
      pwmChannel = _pwmChannel;

      //in Hertz:
      freq = _freq;

      //1-16 Bits
      resolution = _resolution;

    }

	void MyMotor::start(){
		//Assign Pins:
	  
	  // sets the pins as outputs:
	  pinMode(pin1, OUTPUT);
	  pinMode(pin2, OUTPUT);
	  pinMode(enablePin, OUTPUT);
  
	  // configure LED PWM functionalitites
	  ledcSetup(pwmChannel, freq, resolution);
	  
	  // attach the channel to the GPIO to be controlled
	  ledcAttachPin(enablePin, pwmChannel);
	}
	
    void MyMotor::forward(){
      Serial.println(motorName+" moving forward");
      digitalWrite(pin1, LOW);
      digitalWrite(pin2, HIGH); 

	  if (digitalRead(pin1) == HIGH) {
		  Serial.println("pin "+String(pin1)+" still HIGH");
	  }
	  if (digitalRead(pin2) == LOW) {
		  Serial.println("pin " + String(pin2) + " still LOW");
	  }

    }

    void MyMotor::backwards(){
      Serial.println(motorName+" moving backwards");
      digitalWrite(pin1, HIGH);
      digitalWrite(pin2, LOW); 

	  if (digitalRead(pin1) == LOW) {
		  Serial.println("pin " + String(pin1) + " still LOW");
	  }
	  if (digitalRead(pin2) == HIGH) {
		  Serial.println("pin " + String(pin2) + " still HIGH");
	  }

    }

    void MyMotor::stopMotor(){
      Serial.println(motorName+" stopped");
      digitalWrite(pin1, LOW);
      digitalWrite(pin2, LOW); 

    }

    void MyMotor::setDutyCycle(int dutyCycle){
      if (dutyCycle<0 | dutyCycle>= resolution*32){
        Serial.println("---ERROR: speed/dutycycle is "+String(dutyCycle) +", which is higher than dutycycle resolution ("+String(resolution)+")");
      }else{
        ledcWrite(pwmChannel, dutyCycle);  
      }
      
    }

	int MyMotor::getResolution() {
		return resolution;
	}

	

	