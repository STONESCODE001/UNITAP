#include "storage.h"
#include "data_structs.h"
#include <SPIFFS.h>

String getTimestamp() {
  unsigned long seconds = millis() / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  minutes %= 60;
  seconds %= 60;

  char buf[20];
  sprintf(buf, "%02lu:%02lu:%02lu", hours, minutes, seconds);
  return String(buf);
}

void saveAttendanceData() {
  File file = SPIFFS.open("/attendance.txt", "w");
  if (!file) return;

  for (auto &record : attendanceData) {
    file.println(
      record.cardID + "|" +
      record.studentName + "|" +
      record.timestamp + "|" +
      record.entryNumber
    );
  }
  file.close();
}

void loadAttendanceData() {
  attendanceData.clear();
  File file = SPIFFS.open("/attendance.txt", "r");
  if (!file) return;

  while (file.available()) {
    String line = file.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;

    int a = line.indexOf('|');
    int b = line.indexOf('|', a + 1);
    int c = line.indexOf('|', b + 1);

    AttendanceRecord record;
    record.cardID = line.substring(0, a);
    record.studentName = line.substring(a + 1, b);
    record.timestamp = line.substring(b + 1, c);
    record.entryNumber = line.substring(c + 1).toInt();

    attendanceData.push_back(record);
    if (record.entryNumber > entryCounter)
      entryCounter = record.entryNumber;
  }
  file.close();
}
