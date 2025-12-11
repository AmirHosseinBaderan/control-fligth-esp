#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

// ----------------------
//   PIN CONFIG
// ----------------------
#define JST1_X 34
#define JST1_Y 35
#define JST1_SW 25

#define JST2_X 32
#define JST2_Y 33
#define JST2_SW 26

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ----------------------
//   REUSABLE PRINT FUNCTION
// ----------------------
void printText(int x, int y, const String &msg, int size = 1) {
  display.setCursor(x, y);
  display.setTextSize(size);
  display.setTextColor(SSD1306_WHITE);
  display.println(msg);
}

// ----------------------
//   DRAW WIFI STATUS
// ----------------------
void drawWiFiStatus() {
  int status = WiFi.status();
  display.setTextSize(1);

  display.setCursor(100, 0); // top-right corner

  if (status == WL_CONNECTED) {
    display.println("WiFi:OK");
  } else if (status == WL_CONNECT_FAILED) {
    display.println("ERR");
  } else if (status == WL_NO_SSID_AVAIL) {
    display.println("NOAP");
  } else {
    display.println("...");  // trying to connect
  }
}

// ----------------------
//   SETUP
// ----------------------
void setup() {
  Serial.begin(115200);

  // Joystick buttons
  pinMode(JST1_SW, INPUT_PULLUP);
  pinMode(JST2_SW, INPUT_PULLUP);

  // Start OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Display failed");
    for(;;);
  }

  display.clearDisplay();

  // Hello screen
  printText(0, 20, "Hello!", 2);
  display.display();
  delay(1500);

  // Starting WiFi message
  display.clearDisplay();
  printText(0, 20, "Starting WiFi...", 1);
  display.display();

  // WiFi connect
  WiFi.begin(ssid, password);

  delay(500);
}

// ----------------------
//   LOOP
// ----------------------
void loop() {

  // ----------------------
  // JOYSTICK READ
  // ----------------------
  int j1x = analogRead(JST1_X);
  int j1y = analogRead(JST1_Y);
  int j1sw = digitalRead(JST1_SW);

  int j2x = analogRead(JST2_X);
  int j2y = analogRead(JST2_Y);
  int j2sw = digitalRead(JST2_SW);

  // ----------------------
  // OLED UPDATE
  // ----------------------
  display.clearDisplay();

  // WiFi status (always top right)
  drawWiFiStatus();

  // Joystick 1 info
  printText(0, 12, "J1 X:" + String(j1x));
  printText(0, 22, "J1 Y:" + String(j1y));
  printText(0, 32, "J1 SW:" + String(j1sw == LOW ? "Pressed" : "Up"));

  // Joystick 2 info
  printText(70, 12, "J2 X:" + String(j2x));
  printText(70, 22, "J2 Y:" + String(j2y));
  printText(70, 32, "J2 SW:" + String(j2sw == LOW ? "Pressed" : "Up"));

  // Show WiFi IP if connected
  if (WiFi.status() == WL_CONNECTED) {
    printText(0, 50, WiFi.localIP().toString());
  } else {
    printText(0, 50, "Connecting...");
  }

  display.display();

  delay(50);  
}
