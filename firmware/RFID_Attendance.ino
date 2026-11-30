#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ====== CHANGE ONLY THESE 3 LINES ======
const char* WIFI_SSID = "YOUR_HOTSPOT_NAME";
const char* WIFI_PASS = "YOUR_HOTSPOT_PASSWORD";
String SCRIPT_URL = "PASTE_YOUR_/exec_URL_HERE";
// =======================================

#define SS_PIN  5
#define RST_PIN 4
#define BUZZER  27
#define LED     25
#define RELAY   14   // active-LOW: LOW = ON

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // blank LCD? try 0x3F

void show(String l1, String l2 = "") {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(l1.substring(0, 16));
  lcd.setCursor(0, 1); lcd.print(l2.substring(0, 16));
}

void beep(int ms) {
  digitalWrite(BUZZER, HIGH); delay(ms); digitalWrite(BUZZER, LOW);
}

void connectWiFi() {
  show("Connecting WiFi", "Please wait...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) { delay(500); tries++; }
  if (WiFi.status() == WL_CONNECTED) show("WiFi Connected", "Tap your card");
  else show("WiFi Failed", "Check hotspot");
}

String sendToCloud(String uid) {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (WiFi.status() != WL_CONNECTED) return "ERROR";
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, SCRIPT_URL + "?uid=" + uid);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  int code = http.GET();
  String payload = "ERROR";
  if (code > 0) { payload = http.getString(); payload.trim(); }
  Serial.println("HTTP " + String(code) + " -> " + payload);
  http.end();
  return payload;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT); pinMode(LED, OUTPUT); pinMode(RELAY, OUTPUT);
  digitalWrite(BUZZER, LOW); digitalWrite(LED, LOW); digitalWrite(RELAY, HIGH);
  Wire.begin(21, 22);
  lcd.init(); lcd.backlight();
  show("RFID Attendance", "Starting...");
  SPI.begin();
  rfid.PCD_Init();
  connectWiFi();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  Serial.println("Card UID: " + uid);

  show("Card Detected", "Please wait...");
  beep(100);
  String res = sendToCloud(uid);

  if (res.startsWith("OK|")) {
    show(res.substring(3), "Marked Present");
    digitalWrite(LED, HIGH); digitalWrite(RELAY, LOW);
    beep(300); delay(1700);
    digitalWrite(RELAY, HIGH); digitalWrite(LED, LOW);
  } else if (res.startsWith("DUP|")) {
    show(res.substring(4), "Already Marked");
    beep(150); delay(150); beep(150); delay(1500);
  } else if (res == "UNKNOWN") {
    show("Unknown Card", "Not Registered");
    beep(800); delay(1500);
  } else {
    show("Cloud Error", "Try again");
    beep(800); delay(1500);
  }

  show("RFID Attendance", "Tap your card");
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}