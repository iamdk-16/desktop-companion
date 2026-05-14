/*
 * DK COMPANION - Lite Version
 * ESP32 Desktop Companion
 * 
 * Features:
 *   - 29 animated OLED expressions on SH1106/SSD1306 128x64
 *   - Touch sensor to cycle animations
 *   - Startup melody on buzzer
 *   - WiFi AP web dashboard (speed, delay, animation mode)
 * 
 * Hardware:
 *   - ESP32 / ESP32-C3 Mini
 *   - SH1106 or SSD1306 OLED 128x64 (I2C)
 *   - TTP223 capacitive touch sensor (optional)
 *   - Passive buzzer (optional)
 * 
 * Note: This is the lite/open-source version.
 * The full version includes BLE phone sync (NimBLE/Chronos),
 * persistent NVS settings with schema versioning, and an advanced
 * melody engine. Full version is not open source — planned for
 * commercial release.
 * 
 * Author: Dinesh Kunjeda
 * GitHub: github.com/iamdk-16
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <WiFi.h>
#include <WebServer.h>

// Include animation catalog
// Note: animation frame headers not included in this repo.
// Provide your own PROGMEM bitmap arrays in the same format.
#include "dk_animations.h"

// ==================== CONFIGURATION ====================

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C   // Change to 0x3D if display not found

#define PIN_SDA    20          // I2C SDA (ESP32-C3: 20, ESP32: 21)
#define PIN_SCL    21          // I2C SCL (ESP32-C3: 21, ESP32: 22)
#define PIN_TOUCH   1          // TTP223 touch sensor output
#define PIN_BUZZER  2          // Passive buzzer

// WiFi AP credentials
#define WIFI_SSID   "DK-Config"
#define WIFI_PASS   "12345678"

// ==================== GLOBALS ====================

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);

// Runtime settings (not persisted — resets on power cycle in lite version)
struct Settings {
  uint16_t gifSpeed   = 100;    // ms per frame
  uint16_t gifDelay   = 5000;   // ms between animation changes
  bool     randomMode = true;   // true = random, false = sequential
  bool     audioEnabled = true;
} settings;

// Animation state
uint8_t  currentAnim  = 0;
uint8_t  currentFrame = 0;
unsigned long lastFrameTime = 0;
unsigned long lastAnimChange = 0;
bool     showingLogo = true;

// ==================== SETUP ====================

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== DK COMPANION (Lite) ===");

  // I2C + Display
  Wire.begin(PIN_SDA, PIN_SCL);
  if (!display.begin(SCREEN_ADDRESS, true)) {
    Serial.println("SH1106 not found at 0x3C, trying 0x3D...");
    if (!display.begin(0x3D, true)) {
      Serial.println("Display init failed! Check wiring.");
      while (true); // halt
    }
  }
  display.clearDisplay();
  display.display();
  Serial.println("Display OK");

  // Touch + Buzzer
  pinMode(PIN_TOUCH, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  if (settings.audioEnabled) {
    playStartupMelody();
  }

  // WiFi AP
  WiFi.softAP(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi AP: ");
  Serial.print(WIFI_SSID);
  Serial.print("  IP: ");
  Serial.println(WiFi.softAPIP());

  // Web routes
  server.on("/",    handleRoot);
  server.on("/set", HTTP_POST, handleSet);
  server.begin();

  lastAnimChange = millis();
  Serial.println("Ready.");
}

// ==================== MAIN LOOP ====================

void loop() {
  server.handleClient();
  handleTouch();

  unsigned long now = millis();

  // Show startup logo for 3 seconds
  if (showingLogo) {
    if (now - lastAnimChange < 3000) {
      display.clearDisplay();
      display.drawBitmap(0, 0, dk_logo, DK_WIDTH, DK_HEIGHT, SH110X_WHITE);
      display.display();
      delay(50);
      return;
    }
    showingLogo   = false;
    lastAnimChange = now;
    currentAnim   = 0;
    currentFrame  = 0;
  }

  // Advance animation frames
  if (now - lastFrameTime >= settings.gifSpeed) {
    lastFrameTime = now;

    const DKAnimation* anim = &DK_CATALOG[currentAnim];
    uint8_t totalFrames = pgm_read_byte(&anim->frameCount);

    // Draw current frame
    display.clearDisplay();
    const unsigned char* const* frames =
        (const unsigned char* const*)pgm_read_ptr(&anim->frames);
    const unsigned char* frameData =
        (const unsigned char*)pgm_read_ptr(&frames[currentFrame]);
    display.drawBitmap(0, 0, frameData, DK_WIDTH, DK_HEIGHT, SH110X_WHITE);
    display.display();

    currentFrame++;

    if (currentFrame >= totalFrames) {
      currentFrame = 0;
      // Switch animation after gifDelay
      if (now - lastAnimChange >= settings.gifDelay) {
        nextAnimation();
        lastAnimChange = now;
      }
    }
  }

  delay(10);
}

// ==================== ANIMATION CONTROL ====================

void nextAnimation() {
  if (settings.randomMode) {
    uint8_t next = random(DK_ANIMATION_COUNT);
    while (next == currentAnim && DK_ANIMATION_COUNT > 1) {
      next = random(DK_ANIMATION_COUNT);
    }
    currentAnim = next;
  } else {
    currentAnim = (currentAnim + 1) % DK_ANIMATION_COUNT;
  }
  currentFrame = 0;

  const DKAnimation* anim = &DK_CATALOG[currentAnim];
  Serial.print("Animation: ");
  Serial.println((const char*)pgm_read_ptr(&anim->name));
}

// ==================== TOUCH HANDLER ====================

void handleTouch() {
  static unsigned long lastTouch = 0;

  if (digitalRead(PIN_TOUCH) == HIGH) {
    if (millis() - lastTouch > 300) {  // 300ms debounce
      lastTouch = millis();
      nextAnimation();
      lastAnimChange = millis();

      if (settings.audioEnabled) {
        tone(PIN_BUZZER, 800, 50);
      }
    }
  }
}

// ==================== AUDIO ====================

void playStartupMelody() {
  // Simple 3-note startup chime
  tone(PIN_BUZZER, 523, 200); delay(220); // C5
  tone(PIN_BUZZER, 659, 200); delay(220); // E5
  tone(PIN_BUZZER, 784, 400); delay(420); // G5
}

// ==================== WEB DASHBOARD ====================

void handleRoot() {
  String html = R"rawhtml(
<!DOCTYPE html>
<html>
<head>
  <title>DK Config</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial, sans-serif; margin: 0; background: #1a1a1a; color: #fff; }
    .container { max-width: 500px; margin: 30px auto; background: #2d2d2d; padding: 24px; border-radius: 12px; }
    h1 { color: #00ff88; text-align: center; margin-top: 0; }
    .badge { text-align: center; color: #aaa; font-size: 0.85em; margin-bottom: 20px; }
    label { display: block; margin: 14px 0 4px; font-weight: bold; color: #00ff88; font-size: 0.9em; }
    input[type=range] { width: 100%; accent-color: #00ff88; }
    select { width: 100%; padding: 10px; background: #3d3d3d; border: 1px solid #555; color: #fff; border-radius: 6px; font-size: 15px; }
    .val { color: #aaa; font-size: 0.85em; }
    button { background: #00ff88; color: #000; padding: 14px; border: none; cursor: pointer; border-radius: 6px; font-weight: bold; width: 100%; font-size: 16px; margin-top: 20px; }
    button:hover { background: #00cc70; }
    .footer { text-align: center; color: #555; font-size: 0.8em; margin-top: 20px; }
  </style>
</head>
<body>
<div class="container">
  <h1>🍡 DK Config</h1>
  <div class="badge">Lite Version &nbsp;|&nbsp; 29 Animations &nbsp;|&nbsp; ESP32</div>
  <form action="/set" method="POST">

    <label>Frame Speed</label>
    <input type="range" name="speed" min="50" max="500" step="10"
      value=")rawhtml" + String(settings.gifSpeed) + R"rawhtml("
      oninput="document.getElementById('sv').textContent=this.value+' ms'">
    <span class="val" id="sv">)rawhtml" + String(settings.gifSpeed) + R"rawhtml( ms</span>

    <label>Time Between Animations</label>
    <input type="range" name="delay" min="1" max="60" step="1"
      value=")rawhtml" + String(settings.gifDelay / 1000) + R"rawhtml("
      oninput="document.getElementById('dv').textContent=this.value+' sec'">
    <span class="val" id="dv">)rawhtml" + String(settings.gifDelay / 1000) + R"rawhtml( sec</span>

    <label>Animation Order</label>
    <select name="random">
      <option value="1" )rawhtml" + (settings.randomMode ? "selected" : "") + R"rawhtml(>Random</option>
      <option value="0" )rawhtml" + (!settings.randomMode ? "selected" : "") + R"rawhtml(>Sequential</option>
    </select>

    <label>Audio</label>
    <select name="audio">
      <option value="1" )rawhtml" + (settings.audioEnabled ? "selected" : "") + R"rawhtml(>Enabled</option>
      <option value="0" )rawhtml" + (!settings.audioEnabled ? "selected" : "") + R"rawhtml(>Disabled</option>
    </select>

    <button type="submit">Save Settings</button>
  </form>
  <div class="footer">Connect to <strong>DK-Config</strong> &nbsp;|&nbsp; 192.168.4.1</div>
</div>
</body>
</html>
)rawhtml";

  server.send(200, "text/html", html);
}

void handleSet() {
  if (server.hasArg("speed"))
    settings.gifSpeed = constrain(server.arg("speed").toInt(), 50, 500);

  if (server.hasArg("delay"))
    settings.gifDelay = constrain(server.arg("delay").toInt(), 1, 60) * 1000;

  if (server.hasArg("random"))
    settings.randomMode = server.arg("random").toInt();

  if (server.hasArg("audio"))
    settings.audioEnabled = server.arg("audio").toInt();

  Serial.println("Settings updated via web dashboard.");

  // Redirect back to dashboard
  server.sendHeader("Location", "/");
  server.send(303);
}
