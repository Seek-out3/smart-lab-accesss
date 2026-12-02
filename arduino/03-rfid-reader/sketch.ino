#include <SPI.h>
#include <MFRC522.h>

const int SS_PIN = 10; //reader's sda pin
const int RST_PIN = 9; //reser's reset pin
MFRC522 reader(SS_PIN, RST_PIN);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();
  reader.PCD_Init();
  Serial.println("Scan a card...");
}

void loop() {
  // put your main code here, to run repeatedly:
  //stop this round if no new card
  if(!reader.PICC_IsNewCardPresent()) return;
  if(!reader.PICC_ReadCardSerial()) return;

  Serial.print("Card UID:");
  //go through each byte of the UID
  for(byte i = 0; i < reader.uid.size; i++){
    //add a space, plus a leading 0 for small values
    Serial.print(reader.uid.uidByte[i] < 0x10? "0":"");
    Serial.print(reader.uid.uidByte[i], HEX); //print in hexadecimal
  } 
  Serial.println();
  reader.PICC_HaltA();
}
