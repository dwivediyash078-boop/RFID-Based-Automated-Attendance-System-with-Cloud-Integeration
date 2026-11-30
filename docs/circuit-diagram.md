# Circuit Diagram

## Project
RFID-Based Automated Attendance System with Cloud Integration

## Main Components
- ESP32 Development Board
- MFRC522 RFID Reader
- RFID Card
- I2C LCD Display (16x2)
- Buzzer
- LED
- Relay Module

## ESP32 Pin Connections

| Component | ESP32 GPIO |
|---|---|
| RFID SS (SDA) | GPIO 5 |
| RFID RST | GPIO 4 |
| Buzzer | GPIO 27 |
| LED | GPIO 25 |
| Relay | GPIO 14 |

## Communication
- RFID Reader: SPI
- LCD Display: I2C
- Cloud: Wi-Fi

## Circuit Diagram Image

The circuit diagram image will be added here.

## Working
1. RFID card is scanned.
2. ESP32 reads the card information.
3. Attendance status is displayed on LCD.
4. Buzzer and LED provide feedback.
5. Attendance data is sent to the cloud using Wi-Fi.

## Note
The remaining pin connections must be verified
with the actual hardware before final assembly.