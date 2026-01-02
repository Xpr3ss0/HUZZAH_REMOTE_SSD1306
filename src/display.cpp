#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "display.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

bool initDisplay() {
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    return false;
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.display();
  return true;
}

void clearDisplay() {
  display.clearDisplay();
  display.display();
}

void showMessage(const char* message, int line, bool clear) {
  if (clear) {
    display.clearDisplay();
  }
  display.setCursor(0, line * 8); // Each line is 8 pixels high
  display.println(message);
  display.display();
}

// show message in second half of the display
void showMessage2(const char* message, int line, bool clear) {
  if (clear) {
    display.clearDisplay();
  }
  display.setCursor(64, line * 8); // Each line is 8 pixels high
  display.println(message);
  display.display();
}

void showValue(const char* label, int value, int line, bool clear, const char* unit) {
  if (clear) {
    display.clearDisplay();
  }
  display.setCursor(0, line * 8);
  display.print(label);
  display.print(": ");
  display.print(value);

  if (unit) {
    display.print(" ");
    display.println(unit);
  }

  display.display();
}

void renderFrame(JsonArray instructions) {
  display.clearDisplay();
  for (JsonObject instruction : instructions) {
    int x = instruction["x"] | 0;
    int y = instruction["y"] | 0;
    const char* text = instruction["t"] | "";
    int size = instruction["s"] | 1;

    display.setTextSize(size);
    display.setCursor(x, y);
    display.println(text);
  }
  display.display();
}
