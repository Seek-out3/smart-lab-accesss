#include <Servo.h>
//pin names
const int GREEN_LED = 8;
const int RED_LED = 7;
const int BUZZER = 6;
const int SERVO_PIN = 5;

Servo lockServo; // object representing the door lock
void setup() {
  // put your setup code here, to run once:
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lockServo.attach(SERVO_PIN); //link servo to its pin 
  lockServo.write(0); //starts lock
}

void accessGranted(){
  digitalWrite(GREEN_LED, HIGH);
  tone(BUZZER, 1000, 200); //HIGH beeps for 200ms
  lockServo.write(90);
  delay(3000);
  lockServo.write(0);
  digitalWrite(GREEN_LED, LOW);
}

void accessDenied(){
  digitalWrite(RED_LED, HIGH);
  tone(BUZZER, 300, 800); //LOW beeps for 800ms
  delay(1000);
}

void loop() {
  // put your main code here, to run repeatedly:
  accessGranted();
  delay(2000);
  accessDenied();
  delay(2000);
}
