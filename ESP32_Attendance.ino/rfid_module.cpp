#include "rfid_module.h"
#include "config.h"
#include "data_structs.h"
#include <SPI.h>
#include <MFRC522.h>

MFRC522 rfid(SS_PIN, RST_PIN);

void initRFID() {
  SPI.begin();
  rfid.PCD_Init();
}

String readCard() {
  if (!rfid.PICC_IsNewCardPresent()) return "";
  if (!rfid.PICC_ReadCardSerial()) return "";

  String cardID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    cardID += (rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    cardID += String(rfid.uid.uidByte[i], HEX);
  }
  cardID.toUpperCase();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  return cardID;
}

String getStudentName(String cardID) {
  for (auto &record : attendanceData) {
    if (record.cardID == cardID && record.studentName != "") {
      return record.studentName;
    }
  }
  return "";
}
