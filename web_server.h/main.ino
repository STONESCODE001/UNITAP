#include "config.h"
#include "rfid_module.h"
#include "lcd_module.h"
#include "buzzer_led.h"
#include "storage.h"
#include "web_server.h"

void setup() {
    Serial.begin(115200);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    
    initLCD();
    showMessage("Attendance Sys","Starting...");
    
    initRFID();
    
    if(!SPIFFS.begin(true)){
        showMessage("Storage Error!","");
        while(1);
    }
    loadAttendanceData();
    
    WiFi.softAP(ssid,password);
    IPAddress IP = WiFi.softAPIP();
    showMessage("WiFi: "+String(ssid), IP.toString());
    
    initWebServer();
    
    delay(2000);
    showMessage("Ready to Scan","Tap Your Card");
    beep(2);
}

void loop() {
    server.handleClient();
    
    String cardID = readCard();
    if(cardID=="") return;

    String studentName = getStudentName(cardID);
    
    AttendanceRecord record;
    record.cardID = cardID;
    record.studentName = studentName;
    record.timestamp = getTimestamp();
    record.entryNumber = ++entryCounter;
    attendanceData.push_back(record);
    
    saveAttendanceData();
    showMessage(studentName != "" ? studentName : "ID:"+cardID, "Marked! #"+String(entryCounter));
    beep(1); blink(1);
    
    delay(2000);
    showMessage("Ready to Scan","Tap Your Card");
}
