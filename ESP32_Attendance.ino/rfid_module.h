#pragma once
#include <Arduino.h>

void initRFID();
String readCard();
String getStudentName(String cardID);