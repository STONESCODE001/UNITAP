#include "web_server.h"
#include "data_structs.h"
#include "storage.h"
#include "lcd_module.h"
#include <WebServer.h>

WebServer server(80);

const char* htmlPage = "<h1>Attendance System</h1>";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleData() {
  String json = "{\"total\":" + String(attendanceData.size()) + "}";
  server.send(200, "application/json", json);
}

void handleClear() {
  attendanceData.clear();
  entryCounter = 0;
  SPIFFS.remove("/attendance.txt");
  server.send(200, "text/plain", "Cleared");
  showMessage("Data Cleared", "");
}

void initWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.on("/clear", HTTP_POST, handleClear);
  server.begin();
}
