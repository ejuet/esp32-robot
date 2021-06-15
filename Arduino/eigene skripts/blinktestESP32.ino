
/*
 * ESP32 Blink Test
 * 
 */

int ledPin = 4;
void setup() {
  // put your setup code here, to run once:
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("LED on");
  digitalWrite(ledPin, HIGH);

  delay(500);

  Serial.println("LED off");
  digitalWrite(ledPin, LOW);

  delay(500);
  
}
