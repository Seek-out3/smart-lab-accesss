#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

const int SS_PIN = 10; //reader's sda pin
const int RST_PIN = 9; //reser's reset pin
const int GREEN_LED = 8;
const int RED_LED = 7;
const int BUZZER = 6;
const int SERVO_PIN = 5;
MFRC522 reader(SS_PIN, RST_PIN);
Servo lockServo;

bool isBlueCard(){
  if(reader.uid.size != 4) return false;
  return reader.uid.uidByte[0] == 0x01 &&
  reader.uid.uidByte[1] == 0x02 &&
  reader.uid.uidByte[2] == 0x03 &&
  reader.uid.uidByte[3] == 0x04;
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
  for(int i = 0; i<3; i++)
  {
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER, 300, 200); //LOW beeps for 800ms
    delay(200);
    digitalWrite(RED_LED, LOW);
    delay(200);    
  }
   Serial.println("You have no access");
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();
  reader.PCD_Init();
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lockServo.attach(SERVO_PIN);
  lockServo.write(0); //start locked 
  Serial.println("Scan a card...");
}
void loop() {
  // put your main code here, to run repeatedly:
  //stop this round if no new card
  if(!reader.PICC_IsNewCardPresent()) return;
  if(!reader.PICC_ReadCardSerial()) return;
  if(isBlueCard()){
    Serial.println("Access Granted");
    accessGranted();
  } else{
    Serial.println("Access Denied");
    accessDenied();
  }
  reader.PICC_HaltA();
}
