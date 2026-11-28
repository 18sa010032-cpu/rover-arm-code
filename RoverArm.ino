#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* AP_SSID = "RoverArm_AP";
const char* AP_PASS = "12345678";

// Drive motors
const int PIN_L_FWD = D1;
const int PIN_L_REV = D2;
const int PIN_R_FWD = D5;
const int PIN_R_REV = D6;

// Geared arm motors (shoulder/boom lift + claw linkage)
const int PIN_ARM_UP    = D7;
const int PIN_ARM_DOWN  = D8;
const int PIN_GRIP_OPEN = D3;
const int PIN_GRIP_CLOSE = D4;

ESP8266WebServer server(80);
String statusText = "Ready";

void driveStop() {
  digitalWrite(PIN_L_FWD, LOW);
  digitalWrite(PIN_L_REV, LOW);
  digitalWrite(PIN_R_FWD, LOW);
  digitalWrite(PIN_R_REV, LOW);
}

void driveForward() {
  driveStop();
  digitalWrite(PIN_L_FWD, HIGH);
  digitalWrite(PIN_R_FWD, HIGH);
  statusText = "Drive: Forward";
}

void driveBackward() {
  driveStop();
  digitalWrite(PIN_L_REV, HIGH);
  digitalWrite(PIN_R_REV, HIGH);
  statusText = "Drive: Backward";
}

void turnLeft() {
  driveStop();
  digitalWrite(PIN_L_REV, HIGH);
  digitalWrite(PIN_R_FWD, HIGH);
  statusText = "Drive: Left";
}

void turnRight() {
  driveStop();
  digitalWrite(PIN_L_FWD, HIGH);
  digitalWrite(PIN_R_REV, HIGH);
  statusText = "Drive: Right";
}

void armStop() {
  digitalWrite(PIN_ARM_UP, LOW);
  digitalWrite(PIN_ARM_DOWN, LOW);
  digitalWrite(PIN_GRIP_OPEN, LOW);
  digitalWrite(PIN_GRIP_CLOSE, LOW);
}

void armUp() {
  armStop();
  digitalWrite(PIN_ARM_UP, HIGH);
  statusText = "Arm: Up";
}

void armDown() {
  armStop();
  digitalWrite(PIN_ARM_DOWN, HIGH);
  statusText = "Arm: Down";
}

void gripOpen() {
  armStop();
  digitalWrite(PIN_GRIP_OPEN, HIGH);
  statusText = "Gripper: Open";
}

void gripClose() {
  armStop();
  digitalWrite(PIN_GRIP_CLOSE, HIGH);
  statusText = "Gripper: Close";
}

void sendRedirect() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleRoot() {
  String page =
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<style>"
    "body{font-family:sans-serif;background:#1e2229;color:#f1f3f5;margin:0;padding:16px;text-align:center;}"
    ".panel{max-width:420px;margin:0 auto 14px;background:#2a303c;padding:14px;border-radius:10px;}"
    ".grid{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin-top:10px;}"
    "button{width:100%;padding:14px;font-size:15px;font-weight:600;border:0;border-radius:8px;color:#fff;cursor:pointer;}"
    ".drive{background:#2b6cb0;}.arm{background:#2f855a;}.stop{background:#9b2c2c;margin-top:10px;}"
    "</style></head><body>";

  page += "<div class='panel'><h3>Rover & Arm Console</h3><div>" + statusText + "</div></div>";

  page += "<div class='panel'><h4>Wheels</h4><div class='grid'>";
  page += "<a href='/drive/fwd'><button class='drive'>Forward</button></a>";
  page += "<a href='/drive/back'><button class='drive'>Backward</button></a>";
  page += "<a href='/drive/left'><button class='drive'>Left</button></a>";
  page += "<a href='/drive/right'><button class='drive'>Right</button></a>";
  page += "</div><a href='/drive/stop'><button class='stop'>Stop Wheels</button></a></div>";

  page += "<div class='panel'><h4>Robotic Arm</h4><div class='grid'>";
  page += "<a href='/arm/up'><button class='arm'>Up</button></a>";
  page += "<a href='/arm/down'><button class='arm'>Down</button></a>";
  page += "<a href='/arm/open'><button class='arm'>Open</button></a>";
  page += "<a href='/arm/close'><button class='arm'>Close</button></a>";
  page += "</div><a href='/arm/stop'><button class='stop'>Stop Arm</button></a></div>";

  page += "</body></html>";
  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);

  const int motorPins[] = {
    PIN_L_FWD, PIN_L_REV, PIN_R_FWD, PIN_R_REV,
    PIN_ARM_UP, PIN_ARM_DOWN, PIN_GRIP_OPEN, PIN_GRIP_CLOSE
  };
  for (int i = 0; i < 8; i++) {
    pinMode(motorPins[i], OUTPUT);
    digitalWrite(motorPins[i], LOW);
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/drive/fwd",   []() { driveForward();  sendRedirect(); });
  server.on("/drive/back",  []() { driveBackward(); sendRedirect(); });
  server.on("/drive/left",  []() { turnLeft();      sendRedirect(); });
  server.on("/drive/right", []() { turnRight();     sendRedirect(); });
  server.on("/drive/stop",  []() { driveStop(); statusText = "Drive: Stopped"; sendRedirect(); });

  server.on("/arm/up",    []() { armUp();     sendRedirect(); });
  server.on("/arm/down",  []() { armDown();   sendRedirect(); });
  server.on("/arm/open",  []() { gripOpen();  sendRedirect(); });
  server.on("/arm/close", []() { gripClose(); sendRedirect(); });
  server.on("/arm/stop",  []() { armStop(); statusText = "Arm: Stopped"; sendRedirect(); });

  server.begin();
}

void loop() {
  server.handleClient();
}
