// Crack Detector 3000 — CYD bring-up skeleton.
// Verifies display, touch, and RGB LED before sensor code is added.

#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

// --- CYD touch controller (its own SPI bus, separate from the display) ---
constexpr int TOUCH_CLK  = 25;
constexpr int TOUCH_MISO = 39;
constexpr int TOUCH_MOSI = 32;
constexpr int TOUCH_CS   = 33;
constexpr int TOUCH_IRQ  = 36;

// Raw XPT2046 range; rough defaults, calibrate per board later.
constexpr int TOUCH_X_MIN = 200, TOUCH_X_MAX = 3700;
constexpr int TOUCH_Y_MIN = 240, TOUCH_Y_MAX = 3800;

// --- On-board RGB LED (active LOW) ---
constexpr int LED_R = 4;
constexpr int LED_G = 16;
constexpr int LED_B = 17;

TFT_eSPI tft;
SPIClass touchSpi(VSPI);
XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);

static void setLed(bool r, bool g, bool b) {
  digitalWrite(LED_R, r ? LOW : HIGH);
  digitalWrite(LED_G, g ? LOW : HIGH);
  digitalWrite(LED_B, b ? LOW : HIGH);
}

static void drawStaticUi() {
  tft.fillScreen(TFT_BLACK);
  tft.fillRect(0, 0, tft.width(), 36, TFT_DARKCYAN);
  tft.setTextColor(TFT_WHITE, TFT_DARKCYAN);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Crack Detector 3000", tft.width() / 2, 18, 4);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  tft.drawString("Bring-up test: touch the screen", 10, 50, 2);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\nCrack Detector 3000 booting...");

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  setLed(false, false, true);  // blue while starting

  tft.init();
  tft.setRotation(1);  // landscape, USB port on the right
  drawStaticUi();

  touchSpi.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
  touch.begin(touchSpi);
  touch.setRotation(1);

  setLed(false, true, false);  // green = ready
  Serial.println("Display and touch initialised.");
}

void loop() {
  static uint32_t lastTouchMs = 0;

  if (touch.tirqTouched() && touch.touched()) {
    TS_Point p = touch.getPoint();
    int x = constrain(map(p.x, TOUCH_X_MIN, TOUCH_X_MAX, 0, tft.width()), 0, tft.width() - 1);
    int y = constrain(map(p.y, TOUCH_Y_MIN, TOUCH_Y_MAX, 0, tft.height()), 0, tft.height() - 1);

    tft.fillCircle(x, y, 4, TFT_YELLOW);

    char buf[48];
    snprintf(buf, sizeof(buf), "x=%3d y=%3d  raw %4d,%4d   ", x, y, p.x, p.y);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.drawString(buf, 10, tft.height() - 20, 2);
    Serial.println(buf);

    setLed(true, true, false);  // yellow while touched
    lastTouchMs = millis();
  } else if (lastTouchMs && millis() - lastTouchMs > 300) {
    setLed(false, true, false);
    lastTouchMs = 0;
  }

  delay(10);
}
