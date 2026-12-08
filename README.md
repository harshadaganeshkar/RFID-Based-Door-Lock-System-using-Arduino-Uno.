# RFID-Based Door Lock System

An Arduino-based access-control prototype that reads an RFID card, checks its UID against a list of authorized cards, displays the result on a 16×2 I2C LCD, and operates a servo motor to represent locking and unlocking a door.

## Features

- Reads RFID cards using the MFRC522 reader.
- Checks the scanned card UID against a locally stored allowlist.
- Displays **Access Granted** or **Access Denied** on the LCD.
- Rotates a servo to the configured open position for three seconds, then returns it to the locked position.
- Prints scanned UIDs to the Serial Monitor for setup and testing.

## Hardware required

- Arduino Uno (or compatible board)
- MFRC522 RFID reader
- RFID cards/tags compatible with the reader
- 16×2 LCD with I2C backpack
- Servo motor
- Jumper wires and breadboard
- Suitable regulated power supply for the servo, if required

## Wiring (Arduino Uno)

| Module | Module pin | Arduino Uno |
|---|---|---|
| MFRC522 | SDA / SS | D10 |
| MFRC522 | SCK | D13 |
| MFRC522 | MOSI | D11 |
| MFRC522 | MISO | D12 |
| MFRC522 | RST | D9 |
| MFRC522 | 3.3V | 3.3V |
| MFRC522 | GND | GND |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |
| I2C LCD | VCC | 5V (check your LCD module) |
| I2C LCD | GND | GND |
| Servo | Signal | D8 |
| Servo | VCC | Suitable supply for the servo |
| Servo | GND | GND |

**Important wiring notes**
- The MFRC522 module is a **3.3V device**. Do not connect its power pin to 5V. Check logic-level compatibility for your specific board/module.
- A servo can draw more current than the Arduino board can safely provide. Use a suitable regulated external supply when needed, and connect the external supply ground to Arduino GND.
- The LCD I2C address is set to `0x27` in the sketch. Some modules use `0x3F`; change the address if required.

## Software requirements

Install the Arduino IDE and these libraries using **Sketch → Include Library → Manage Libraries**:

1. `MFRC522` (commonly listed as MFRC522 by GithubCommunity)
2. `LiquidCrystal_I2C`
3. `Servo` (usually included with the Arduino IDE)
4. `SPI` and `Wire` (included with the Arduino AVR core)

## Setup and upload

1. Clone or download this repository.
2. Open `src/RFID_Door_Lock.ino` in the Arduino IDE.
3. Select the correct board and COM port.
4. Replace `YOUR_CARD_UID_1` and `YOUR_CARD_UID_2` in `validCards[]` with your authorized card UIDs. Use the Serial Monitor at **9600 baud** to read a scanned UID.
5. Keep real card UIDs private. Do not commit them to a public repository.
6. Check the LCD I2C address and wiring.
7. Upload the sketch.
8. Scan an authorized card and verify the LCD and servo response. Test with an unlisted card too.

## How it works

1. The MFRC522 detects a card and reads its UID.
2. The sketch converts the UID to uppercase hexadecimal text.
3. The UID is compared with the authorized-card list.
4. If it matches, the LCD shows access granted and the servo moves to 90° for three seconds before returning to 0°.
5. If it does not match, the LCD shows access denied.

## Repository structure

```text
rfid-door-lock-system/
├── src/
│   └── RFID_Door_Lock.ino
├── docs/
│   └── WIRING.md
├── .gitignore
├── LICENSE
└── README.md
```

## Limitations and security note

This is an educational prototype, not a certified or high-security door access system. A card UID alone can be copied or emulated on some RFID systems, and the UID allowlist is stored in the sketch. Do not use this design as the only security measure for a real building or for protecting valuable property. Use appropriate commercial access-control hardware and professional installation for real doors.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).
