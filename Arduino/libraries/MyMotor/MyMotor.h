#ifndef _MYMOTOR_H
#define _MYMOTOR_H
#include <Arduino.h>


class MyMotor
{
  public:
    MyMotor(String _motorName, int _pin1, int _pin2, int _enablePin, int _pwmChannel, int _freq = 30000,  int _resolution = 8);
    void start();
	void forward();
    void backwards();
    void stopMotor();
    void setDutyCycle(int dutyCycle);
	int getResolution();
	//void decode(String imgTxt);
	void decode(std::vector<unsigned char> png);
	void test();
  private:
    String motorName;
    int pin1;
    int pin2;
    int enablePin;

    //PWM:
    int freq;
    int pwmChannel;
    int resolution;

};

#endif