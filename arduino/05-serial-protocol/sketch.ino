#include <SPI.h>       // SPI communication
#include <MFRC522.h>   // RFID reader library
#include <Servo.h>     // servo library

// Pin names
const int SS_PIN = 10;     // reader select pin
const int RST_PIN = 9;     // reader reset pin
const int GREEN_LED = 8;   // access granted light
const int RED_LED = 7;     // access denied light
const int BUZZER = 6;      // sound
const int SERVO_PIN = 5;   // door lock motor

MFRC522 reader(SS_PIN, RST_PIN); // the RFID reader
Servo lockServo;                 // the lock

void accessGranted() {
  digitalWrite(GREEN_LED, HIGH); // green on
  tone(BUZZER, 1000, 200);       // high beep
  lockServo.write(90);           // unlock
  delay(3000);                   // stay open 3 seconds
  lockServo.write(0);            // lock again
  digitalWrite(GREEN_LED, LOW);  // green off
}

void accessDenied() {
  for (int i = 0; i < 3; i++) {  // repeat 3 times
    digitalWrite(RED_LED, HIGH); // red on
    tone(BUZZER, 300, 200);      // short low beep
    delay(200);                  // wait during the beep
    digitalWrite(RED_LED, LOW);  // red off
    delay(200);                  // gap
  }
}

// Turn the card's UID bytes into text like "01020304"
String readUid() {
  String uid = "";                              // start empty
  for (byte i = 0; i < reader.uid.size; i++) {  // each byte of the UID
    if (reader.uid.uidByte[i] < 0x10) uid += "0"; // keep two digits per byte
    uid += String(reader.uid.uidByte[i], HEX);    // add the byte in hexadecimal
  }
  uid.toUpperCase();                            // capital letters, like the web app
  return uid;
}

void setup() {
  Serial.begin(9600);            // messages to and from the computer
  Serial.setTimeout(5000);       // wait at most 5 seconds for an answer
  SPI.begin();                   // start SPI
  reader.PCD_Init();             // start the reader
  pinMode(GREEN_LED, OUTPUT);    // LEDs are outputs
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);       // buzzer is an output
  lockServo.attach(SERVO_PIN);   // link the servo to its pin
  lockServo.write(0);            // start locked
}

void loop() {
  if (!reader.PICC_IsNewCardPresent()) return; // no new card: stop
  if (!reader.PICC_ReadCardSerial()) return;   // unreadable: stop

  Serial.print("UID:");          // tell the computer which card
  Serial.println(readUid());

  // wait for the computer's answer (ends at a new line, or after 5 s)
  String answer = Serial.readStringUntil('\n');
  answer.trim();                 // remove spaces and hidden line-end characters

  if (answer == "GRANTED") {
    accessGranted();             // only an explicit GRANTED opens the lock
  } else {
    accessDenied();              // DENIED, wrong text or no answer: refuse
  }

  reader.PICC_HaltA();           // finish with this card
}