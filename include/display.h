#pragma once
# include <Arduino.h>
# include <ArduinoJson.h>

enum DisplayStatus {
    DISPLAY_OK = 0,
    DISPLAY_INIT_ERROR,
    DISPLAY_INACTIVE
};

bool initDisplay();

void showMessage(const char* message, int line = 0, bool clear = false);
void showMessage2(const char* message, int line = 0, bool clear = false);

void showValue(const char* label, int value, int line, bool clear = false, const char* unit = nullptr);

void renderFrame(JsonArray instructions);

void clearDisplay();

