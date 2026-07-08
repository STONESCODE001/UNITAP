#pragma once
#include <Arduino.h>
#include <vector>

struct AttendanceRecord {
  String cardID;
  String studentName;
  String timestamp;
  unsigned long entryNumber;
};

extern std::vector<AttendanceRecord> attendanceData;
extern unsigned long entryCounter;