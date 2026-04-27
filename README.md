# Take a Seat — Interactive Exhibition Tech

Wireless sensor system for **Take a Seat**, an interactive film and performance exhibition set around a reimagined Asian banquet table. Audiences take a seat at the table and their presence triggers projection, sound, and video through TouchDesigner.

---

## System Overview

Five wireless sender boards (one per chair) detect when a seat is occupied and send their state to a single receiver board via ESP-NOW. The receiver relays all chair states to TouchDesigner over USB serial.

```
[Chair 1 - ESP32 + Sensor] ──┐
[Chair 2 - ESP32 + Sensor] ──┤
[Chair 3 - ESP32 + Sensor] ──┤──► ESP-NOW (wireless) ──► [Receiver ESP32] ──► Serial USB ──► TouchDesigner
[Chair 4 - ESP32 + Sensor] ──┤
[Chair 5 - ESP32 + Sensor] ──┘
```

### Why ESP-NOW?
ESP-NOW is a peer-to-peer protocol built into the ESP32 chip. It requires no WiFi router, making the system fully independent of venue network infrastructure — critical for a live exhibition environment.

---

## Hardware

| Component | Quantity | Role |
|---|---|---|
| ESP32-WROOM-32E (prototype) | 3 | Sender x2, Receiver x1 |
| Seeed XIAO ESP32C3 (final) | 5 | Sender (chair) |
| ESP32 DevKit (final) | 1 | Receiver (with laptop) |
| LiPo 500mAh battery | 5 | Power for sender boards |
| Momentary button / pressure sensor | 5 | Chair input |

---

## Project Structure

```
take-a-seat/
├── TakeASeat_Receiver/         # PlatformIO project — receiver board
│   ├── src/
│   │   └── main.cpp
│   └── platformio.ini
│
├── TakeASeat_Sender/           # PlatformIO project — all sender boards
│   ├── include/
│   │   └── config.h            # ← edit this per board before flashing
│   ├── src/
│   │   └── main.cpp
│   └── platformio.ini
│
└── README.md
```

---

## Setup

### Requirements
- [PlatformIO](https://platformio.org/) (VS Code extension)
- ESP32 Arduino framework (installed automatically by PlatformIO)

### 1. Get the Receiver's MAC Address

Flash the receiver board once with this sketch to print its MAC address:

```cpp
#include <WiFi.h>
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.println(WiFi.macAddress());
}
void loop() {}
```

Copy the MAC address from Serial Monitor.

### 2. Configure and Flash the Receiver

Open `TakeASeat_Receiver/` in VS Code as its own PlatformIO project and upload.

### 3. Configure and Flash Each Sender

Before flashing each sender board, edit `TakeASeat_Sender/include/config.h`:

```cpp
#define CHAIR_ID 1   // Change to 1, 2, 3, 4, or 5
#define BUTTON_PIN 4 // GPIO pin for button/sensor

uint8_t RECEIVER_MAC[] = {0xAB, 0x12, 0xCD, 0x34, 0xEF, 0x56}; // paste your MAC here
```

Then upload to that board. Repeat for each sender, incrementing `CHAIR_ID` each time.

---

## Serial Output Format

The receiver sends a comma-separated string to TouchDesigner on every state change:

```
0,0,0,0,0   ← all chairs empty
1,0,0,0,0   ← chair 1 occupied
1,1,0,0,0   ← chairs 1 and 2 occupied
```

Values: `1` = occupied/pressed, `0` = empty/released

---

## TouchDesigner

- **Serial DAT** — port `/dev/cu.usbserial-XXXX`, baud `115200`, stop bits `1`
- **Convert DAT** — splits comma-separated string into 5 columns
- **Select DATs (x5)** — one per chair, selects its column
- **Dat to CHOP (x5)** — converts DAT value to CHOP channel for use in the network

---

## Flashing Multiple Boards

Open `TakeASeat_Sender/` in VS Code. For each board:

1. Edit `config.h` — set `CHAIR_ID`
2. Plug in the board
3. Upload
4. Unplug, label the board, set aside

Each board only needs `config.h` changed — `main.cpp` is identical across all senders.

---

## About the Project

**Take a Seat** is an interactive film and performance exhibition set around a reimagined Asian banquet table — round, grand, laden with warm food on a lazy susan, and simmering with everything families carry but rarely say aloud.

The piece explores the tension of a universal diaspora experience: the guilt of leaving, the longing to return, and the strange ache of sitting at a table that still feels like home even when you've become a stranger to it.

The exhibition unfolds through projection and sound art in three circular chapters — **Reunion**, **Chaos**, and **Longing** — and audiences are invited to literally take a seat at the table and become part of the meal.