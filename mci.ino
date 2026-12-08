#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 8   // Servo signal connected to digital pin 8

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27 or 0x3F depending on your LCD
Servo doorServo;

// List of authorized card UIDs (no spaces, uppercase)
String validCards[] = {
  "4CDD7C05",
  "430D361C",
  "C34E86FA",
  "3E932D06"
};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  doorServo.attach(SERVO_PIN);
  doorServo.write(0);  // Start with door closed

  lcd.setCursor(0, 0);
  lcd.print("Place your card");
  lcd.setCursor(0, 1);
  lcd.print("to unlock door");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  // Convert UID to string
  String uidString = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uidString += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    uidString += String(rfid.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  Serial.print("Card UID: ");
  Serial.println(uidString);

  // Check authorization
  bool authorized = false;
  for (String valid : validCards) {
    if (uidString == valid) {
      authorized = true;
      break;
    }
  }

  lcd.clear();
  if (authorized) {
    lcd.setCursor(0, 0);
    lcd.print("Door Open");
    lcd.setCursor(0, 1);
    lcd.print(uidString);

    doorServo.write(90);   // Rotate servo to 90 degrees
    delay(3000);           // Keep door open for 3 seconds
    doorServo.write(0);    // Close door
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print(uidString);
    delay(3000);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place your card");
  lcd.setCursor(0, 1);
  lcd.print("to unlock door");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}