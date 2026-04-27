#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

typedef struct Message {
  int chairID;
  int state;
} Message;

Message incoming;

// Store state for all 5 chairs
int chairStates[6] = {0, 0, 0, 0, 0, 0}; // index 1-5, index 0 unused

void sendAllStates() {
  // Format: "0,0,0,0,0" matching your TD convert DAT
  String msg = String(chairStates[1]) + "," +
               String(chairStates[2]) + "," +
               String(chairStates[3]) + "," +
               String(chairStates[4]) + "," +
               String(chairStates[5]);
  Serial.println(msg);
}

void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  memcpy(&incoming, data, sizeof(incoming));

  // Update the state for that chair
  if (incoming.chairID >= 1 && incoming.chairID <= 5) {
    chairStates[incoming.chairID] = incoming.state;
  }

  sendAllStates();
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  Serial.println("=== TAKE A SEAT — RECEIVER ===");
  Serial.println("MAC Address: " + WiFi.macAddress());
  Serial.println("==============================");

  if (esp_now_init() != ESP_OK) {
    Serial.println("ERROR: ESP-NOW init failed");
    return;
  }

  esp_now_register_recv_cb(onReceive);

  // Send initial zeroed state to TD on boot
  sendAllStates();
  Serial.println("Listening for chair signals...");
}

void loop() {}