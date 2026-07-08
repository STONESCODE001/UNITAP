/*
 * ESP32_Attendance_System.ino
 * Enhanced RFID Attendance System with Session Management
 * 
 * Version: 2.0
 * Features:
 * - Rotary encoder for course/duration selection
 * - TIME IN / TIME OUT tracking
 * - 9-minute grace period after class
 * - Web dashboard for session control
 * - Mandatory tap-out to prevent cheating
 * 
 * Hardware Required:
 * - ESP32 Dev Board
 * - RC522 RFID Module
 * - Rotary Encoder
 * - LCD1602 (I2C)
 * - Buzzer
 * - LED
 * - RFID Cards/Tags
 */

#include <WiFi.h>
#include <SPI.h>

// Include all modules
#include "config.h"
#include "rfid_handler.h"
#include "display_handler.h"
#include "rotary_encoder.h"
#include "courses.h"
#include "sessions.h"
#include "data_storage.h"
#include "menu_system.h"
#include "web_server.h"

// Last card read time (for debouncing)
unsigned long lastCardReadTime = 0;

void setup() {
  // Initialize Serial
  Serial.begin(SERIAL_BAUD);
  Serial.println("\n\n========================================");
  Serial.println("ESP32 ATTENDANCE SYSTEM v2.0");
  Serial.println("Session-Based Tracking");
  Serial.println("========================================\n");
  
  // Initialize GPIO pins
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  
  // Initialize LCD
  initDisplay();
  displayMessage("Attendance Sys", "Initializing...");
  
  // Initialize RFID
  initRFID();
  
  // Initialize rotary encoder
  initEncoder();
  
  // Initialize SPIFFS
  if (!initStorage()) {
    displayError("Storage Failed!");
    while(1) {
      feedbackError();
      delay(1000);
    }
  }
  
  // Load courses
  loadCourses();
  
  // Load attendance data
  loadAttendanceData();
  
  // Setup WiFi Access Point
  Serial.println("Setting up WiFi Access Point...");
  WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
  IPAddress IP = WiFi.softAPIP();
  
  Serial.print("AP SSID: ");
  Serial.println(WIFI_SSID);
  Serial.print("AP Password: ");
  Serial.println(WIFI_PASSWORD);
  Serial.print("AP IP: ");
  Serial.println(IP);
  
  // Display WiFi info
  displayMessage("WiFi: " + String(WIFI_SSID), IP.toString());
  delay(2000);
  
  // Initialize web server
  initWebServer();
  
  // System ready
  Serial.println("\n========================================");
  Serial.println("SYSTEM READY");
  Serial.print("Courses loaded: ");
  Serial.println(getNumCourses());
  Serial.print("Records loaded: ");
  Serial.println(attendanceData.size());
  Serial.println("========================================\n");
  
  // Display idle state
  displayIdleState();
  beep(BEEP_SUCCESS);
}

void loop() {
  // Handle web server requests
  server.handleClient();
  
  // Update session state (check for end time)
  updateSessionState();
  
  // Update menu state
  updateMenuState();
  
  // Handle menu navigation
  handleMenuNavigation();
  
  // Handle RFID card scanning
  if (isCardPresent()) {
    // Debounce - prevent multiple reads
    if (millis() - lastCardReadTime < CARD_READ_DELAY) {
      haltCard();
      return;
    }
    
    // Read card
    String cardID = readCardID();
    lastCardReadTime = millis();
    
    // Process card based on session state
    if (hasActiveSession()) {
      // Get student name
      String studentName = getStudentName(cardID);
      String displayName = (studentName != "") ? studentName : "ID: " + cardID.substring(0, 8);
      
      // Process tap (TIME IN or TIME OUT)
      String result = processCardTap(cardID, getCurrentCourseCode(), activeSession.startTime);
      
      // Display result
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(displayName.substring(0, LCD_COLS));
      lcd.setCursor(0, 1);
      lcd.print(result);
      
      // Feedback based on result
      if (result == MSG_TIME_IN) {
        feedbackSuccess();
        printCardInfo(cardID);
        Serial.println("[TIME IN] " + displayName);
      } else if (result == MSG_TIME_OUT) {
        feedbackTimeOut();
        Serial.println("[TIME OUT] " + displayName);
      } else {
        feedbackError();
        Serial.println("[ERROR] " + result);
      }
      
      // Wait then return to session display
      delay(2000);
      if (isSessionActive()) {
        displayActiveClass();
      } else if (isInGracePeriod()) {
        displayEndedClass();
      }
      
    } else {
      // No active session
      displayMessage("No Active Class", "Start Session 1st");
      feedbackError();
      Serial.println("[ERROR] Card tapped with no active session");
      delay(2000);
      displayIdleState();
    }
    
    haltCard();
  }
  
  // Small delay
  delay(50);
}

/*
 * ========================================
 * SYSTEM LOGIC SUMMARY
 * ========================================
 * 
 * STATES:
 * 1. IDLE - No session, waiting for setup
 * 2. SELECT_COURSE - Choosing course
 * 3. SELECT_DURATION - Choosing duration
 * 4. CONFIRM_START - Confirming start
 * 5. CLASS_ACTIVE - Session running
 * 6. CLASS_ENDED - Grace period (9 mins)
 * 
 * CARD TAP LOGIC:
 * - First tap → TIME IN (record timeIn)
 * - Second tap → TIME OUT (record timeOut)
 * - Third tap → Error (already processed)
 * 
 * SESSION END:
 * - Auto-end when time expires
 * - Enter 9-minute grace period
 * - Mark incomplete: students with only TIME IN
 * - After grace period → close session
 * 
 * WEB DASHBOARD:
 * - View live attendance
 * - Start/end sessions
 * - Export data
 * - Register students
 * 
 * ========================================
 */