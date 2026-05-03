#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>   // SH1106 library (replaces Adafruit_SSD1306)
#include "VideoFrame.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

unsigned long previousMillis = 0;
int currentFrame = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9); // ESP32-C3 Mini: SDA = GPIO8, SCL = GPIO9

  if (!display.begin(0x3C, true)) {  // SH1106 uses different begin() format
    Serial.println(F("OLED not found. Check wiring!"));
    for (;;);
  }

  Wire.setClock(800000);
  display.clearDisplay();
  display.display();
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= FRAME_DELAY) {
    previousMillis = currentMillis;

    display.clearDisplay();
    display.drawBitmap(0, 0, video_frames[currentFrame], SCREEN_WIDTH, SCREEN_HEIGHT, SH110X_WHITE); // WHITE → SH110X_WHITE
    display.display();

    currentFrame++;
    if (currentFrame >= TOTAL_FRAMES) {
      currentFrame = 0;
    }
  }
}
