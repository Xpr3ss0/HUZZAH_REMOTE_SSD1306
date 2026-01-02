#include <Arduino.h>
#include "network.h"
#include "display.h"

// define LED pin as GPIO 13
const int LEDPIN = 13;

// initialize status structs
WifiStatus wifiStatus = WIFI_DISCONNECTED;
ServerStatus serverStatus = SERVER_CLOSED;
DisplayStatus displayStatus = DISPLAY_INACTIVE;

enum LedStatus {
  OFF = LOW,
  ON = HIGH
};

int setLedState(LedStatus state) {
  digitalWrite(LEDPIN, state);
  return state;
}

void setup() {

  // initialize serial communication at 115200 baud
  Serial.begin(115200);
  Serial.println();
  Serial.println("HUZZAH REMOTE SSD1306 Starting...");

  // initialize display
  if (initDisplay()) {
    Serial.println("Display initialized.");
    displayStatus = DisplayStatus::DISPLAY_OK;
    showMessage("Display Initialized", 0);

  } else {
    Serial.println("Display initialization failed.");
    displayStatus = DisplayStatus::DISPLAY_INIT_ERROR;
  }


  if (displayStatus == DisplayStatus::DISPLAY_OK) {
    showMessage("Led test...", 1);
  }
  // set LED pin as output
  pinMode(LEDPIN, OUTPUT);

  // blink LED three times
  for (int i = 0; i < 3; i++) {
    setLedState(ON);
    delay(200);
    setLedState(OFF);
    delay(200);
  }


  if (displayStatus == DisplayStatus::DISPLAY_OK) {
    showMessage("Init Network...", 2);
  }
  // initialize network
  networkLoop();

  // initialize server
  if (displayStatus == DisplayStatus::DISPLAY_OK) {
    showMessage("Init Server...", 4);
  }
  serverInit();

  Serial.println("HUZZAH REMOTE SSD1306 Setup Complete.");
  if (displayStatus == DisplayStatus::DISPLAY_OK) {
    showMessage("Setup Complete. Awaiting frames.", 6);
  }
  
}


void loop() {
  // say hello every second
  networkLoop(); // maintain network connection

  // pull latest status
  wifiStatus = getLastWifiStatus();
  serverStatus = getLastServerStatus();


  
  if (isFrameReady()) {

    setLedState(ON); // turn on LED to indicate frame received
    FrameData* frame = getFrameData();
    if (frame->valid) {
      Serial.println("Frame received:");
      serializeJson(frame->json, Serial);
      Serial.println();

      // expected JSON format: { "e": [<list of display write instructions>] }
      // each instruction: { "x": <cursor x>, "y": <cursor y>, "t": "<text>", "s": <text size>}
      JsonArray instructions = frame->json["e"].as<JsonArray>();
      renderFrame(instructions);
      Serial.println("Frame rendered.");

    } else {
      Serial.println("Invalid frame received.");
    }

    clearFrameData();
    setLedState(OFF); // turn off LED after processing frame
  }
    
}
