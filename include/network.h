#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

enum WifiStatus {
    WIFI_OK = 0,
    WIFI_FS_ERROR,
    WIFI_CONFIG_ERROR,
    WIFI_TIMEOUT,
    WIFI_DISCONNECTED,
    WIFI_CONNECTING,
    WIFI_CONNECTION_PROBLEM
};

enum ServerStatus {
    SERVER_OK = 0,
    SERVER_CLOSED,
    PENDING_REJECTED,
    BUFFER_OVERFLOW,
    JSON_PARSE_ERROR
};

struct FrameData {
    JsonDocument json;
    bool valid = false;
};


void serverInit();
void serverClose();
void networkLoop();
WifiStatus getLastWifiStatus();
ServerStatus getLastServerStatus();
bool isFrameReady();
FrameData* getFrameData();
void clearFrameData();