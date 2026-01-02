#include "network.h"
#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>


/*
Network management:
 - WiFi connection (non-blocking, state-machine style)
 - AsyncWebServer for receiving JSON frames

Uses edge-triggered status logging. Status structs represent the most rescent status-changing event.
No long-term error flagging implemented.
*/

static WifiStatus lastWifiStatus = WifiStatus::WIFI_DISCONNECTED; // initial state, will be updated in networkLoop()
static void connectWifi() {
    const char* ssid = "Xpr3ss0Net_2.4GHz";
    const char* password = "C8H10N4O2";
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
}


static AsyncWebServer server(80);
static FrameData frame;
static uint8_t buffer[1024];
static size_t received = 0;
static ServerStatus lastServerStatus = ServerStatus::SERVER_CLOSED;
static bool frameReady = false;

void serverInit() {
    
    // Setup POST handler for /frame endpoint   
    server.on("/frame", HTTP_POST, [](AsyncWebServerRequest *request){}, nullptr,
        [](AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {
            
            if (frameReady) {
                // Previous frame not yet processed
                lastServerStatus = ServerStatus::PENDING_REJECTED;
                request->send(409); // Conflict
                return;
            }

            if (index == 0) {
                // New frame transmission started
                received = 0;

                // Check if frame size exceeds buffer
                if (total > sizeof(buffer)) {
                    lastServerStatus = ServerStatus::BUFFER_OVERFLOW;
                    request->send(413); // Payload Too Large
                    return;
                }
            }

            if (received + len > sizeof(buffer)) {
                // Buffer overflow
                lastServerStatus = ServerStatus::BUFFER_OVERFLOW;
                request->send(413); // Payload Too Large
                return;
            }

            // Append next chunk to buffer
            memcpy(buffer + received, data, len);
            received += len;

            if (received == total) {
                // Full frame received, attempt to parse JSON
                frame.json.clear(); 
                DeserializationError err = deserializeJson(frame.json, buffer, received);

                if (err) {
                    lastServerStatus = ServerStatus::JSON_PARSE_ERROR;
                    request->send(400); // Bad Request
                    return;
                }

                // Successfully received and parsed frame
                frame.valid = true;
                frameReady = true;
                lastServerStatus = ServerStatus::SERVER_OK;
                request->send(200); // OK
                return;
            }

        }

    );

    server.begin();
    lastServerStatus = ServerStatus::SERVER_OK;

}

void serverClose() {
    server.end();
    lastServerStatus = ServerStatus::SERVER_CLOSED;
}

static unsigned long lastWifiConnectedTime = 0;
static unsigned long lastWifiReconnectAttempt = 0;
static const unsigned long wifiReconnectInterval = 10000;
static const unsigned long wifiProblemThreshold = 30000;

// function to be called regularly in main loop, takes care of network maintenance (just WiFi for now)
void networkLoop() {

    // Handle WiFi reconnection
    if (WiFi.status() == WL_CONNECTED) {
        // all good
        lastWifiStatus = WifiStatus::WIFI_OK;
        lastWifiConnectedTime = millis();
        lastWifiReconnectAttempt = 0;
    } else {
        // handle reconnection attempts
        lastWifiStatus = WifiStatus::WIFI_CONNECTING;
        unsigned long currentTime = millis();
        if (lastWifiReconnectAttempt == 0 || (currentTime - lastWifiReconnectAttempt) >= wifiReconnectInterval) {
            connectWifi();
            lastWifiReconnectAttempt = currentTime;
        }

        // initialize lastWifiConnectedTime if it's zero
        if (lastWifiConnectedTime == 0) {
            lastWifiConnectedTime = currentTime;
        }

        // check for connection problem
        if (currentTime - lastWifiConnectedTime >= wifiProblemThreshold) {
            lastWifiStatus = WifiStatus::WIFI_CONNECTION_PROBLEM;
        }
    }

    // nothing else for now
}

WifiStatus getLastWifiStatus() {
    return lastWifiStatus;
}

ServerStatus getLastServerStatus() {
    return lastServerStatus;
}

bool isFrameReady() {
    return frameReady;
}

FrameData* getFrameData() {
    return frameReady ? &frame : nullptr;
}

void clearFrameData() {
    frameReady = false;
    frame.valid = false;
    frame.json.clear();
}