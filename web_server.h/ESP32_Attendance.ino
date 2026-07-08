#include <WiFi.h>
#include <SPIFFS.h>

#include "config.h"
#include "data_structs.h"
#include "rfid_module.h"
#include "lcd_module.h"
#include "buzzer_led.h"
#include "storage.h"
#include "web_server.h"

std::vector<AttendanceRecord> attendanceData;
unsigned long entryCounter = 0;

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  initLCD();
  showMessage("Attendance Sys", "Starting...");

  initRFID();

  if (!SPIFFS.begin(true)) {
    showMessage("SPIFFS Error", "");
    while (1);
  }

  loadAttendanceData();

  WiFi.softAP(ssid, password);
  initWebServer();

  showMessage("Ready to Scan", "Tap Card");
  beep(2);
}

void loop() {
  String cardID = readCard();
  if (cardID == "") return;

  String name = getStudentName(cardID);

  AttendanceRecord record;
  record.cardID = cardID;
  record.studentName = name;
  record.timestamp = getTimestamp();
  record.entryNumber = ++entryCounter;

  attendanceData.push_back(record);
  saveAttendanceData();

  showMessage(name != "" ? name : cardID, "Marked!");
  beep(1);
  blink(1);
  delay(2000);
  showMessage("Ready to Scan", "Tap Card");
}
