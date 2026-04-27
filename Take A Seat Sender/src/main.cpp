#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <config.h>

// Message structure — must match receiver exactly
typedef struct Message {
  int chairID;
  int state; // 1 = pressed, 0 = released
} Message;

Message outgoing;
esp_now_peer_info_t peerInfo;

// int lastButtonState = HIGH;
int blinkState = 0;
unsigned long lastBlinkTime = 0;
const unsigned long BLINK_INTERVAL = 1000; // ms between sends

void setup() {
  Serial.begin(115200);
  // pinMode(BUTTON_PIN, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);

  Serial.println("=== TAKE A SEAT — SENDER " + String(CHAIR_ID) + " ===");

  if (esp_now_init() != ESP_OK) {
    Serial.println("ERROR: ESP-NOW init failed");
    return;
  }

  // Register receiver as peer
  memcpy(peerInfo.peer_addr, RECEIVER_MAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("ERROR: Failed to add receiver as peer");
    return;
  }

  Serial.println("Chair " + String(CHAIR_ID) + " ready — blinking test mode");
}

void loop() {
  // int buttonState = digitalRead(BUTTON_PIN);
  //
  // // Only send on state change (press or release)
  // if (buttonState != lastButtonState) {
  //   delay(50); // debounce
  //
  //   // Re-read after debounce to confirm
  //   if (digitalRead(BUTTON_PIN) == buttonState) {
  //     outgoing.chairID = CHAIR_ID;
  //     outgoing.state = (buttonState == LOW) ? 1 : 0; // LOW = pressed (pullup)
  //
  //     esp_now_send(RECEIVER_MAC, (uint8_t *)&outgoing, sizeof(outgoing));
  //     Serial.println("Sent → Chair " + String(CHAIR_ID) + ": " + String(outgoing.state));
  //
  //     lastButtonState = buttonState;
  //   }
  // }

  // Blinker: toggle state every BLINK_INTERVAL and send
  if (millis() - lastBlinkTime >= BLINK_INTERVAL) {
    lastBlinkTime = millis();
    blinkState = !blinkState;

    outgoing.chairID = CHAIR_ID;
    outgoing.state = blinkState;

    esp_now_send(RECEIVER_MAC, (uint8_t *)&outgoing, sizeof(outgoing));
    Serial.println("Sent → Chair " + String(CHAIR_ID) + ": " + String(outgoing.state));
  }
}