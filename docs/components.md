Hardware Components – RFID Based Automated Attendance System

1. ESP32 Development Board

ESP32 is the main microcontroller of the project. It controls the RFID reader, LCD display, buzzer, LED and relay. It also provides Wi-Fi connectivity for cloud integration.

2. RFID Reader (MFRC522)

The MFRC522 RFID reader is used to scan RFID cards or tags. It reads the card identification data and sends it to the ESP32 for processing.

3. RFID Cards or Tags

RFID cards are used to identify registered users. Each card contains a unique identification number (UID).

4. I2C LCD Display (16×2)

The LCD displays system messages such as:

- RFID Attendance
- Tap Your Card
- Attendance Marked
- Unknown Card
- Cloud Error

5. Buzzer

The buzzer provides audio feedback during card scanning and attendance operations.

6. LED

The LED provides visual indication of the system's status.

7. Relay Module

The relay is controlled by the ESP32 and can be used for switching an external electrical load.

8. Connecting Wires

Connecting wires are used to establish electrical connections between the ESP32 and other hardware components.

9. Breadboard

The breadboard helps in making temporary circuit connections without soldering.

10. Power Supply

A suitable power supply is required to operate the ESP32 and connected modules.

---

Main Controller

Microcontroller: ESP32

RFID Module: MFRC522

Display: I2C LCD 16×2

Communication: SPI, I2C and Wi-Fi

Project Category: Internet of Things (IoT)