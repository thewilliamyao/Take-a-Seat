#pragma once
 
// =============================================
// CHANGE THESE TWO LINES FOR EACH SENDER BOARD
// =============================================
 
#define CHAIR_ID 2        // 1, 2, 3, 4, or 5
#define BUTTON_PIN 4      // GPIO pin your button is wired to
 
// =============================================
// PASTE RECEIVER MAC ADDRESS HERE
// (printed to Serial when receiver boots)
// Format: {0xAB, 0x12, 0xCD, 0x34, 0xEF, 0x56}
// =============================================
 
uint8_t RECEIVER_MAC[] = {0x30, 0xC9, 0x22, 0xD4, 0x3C, 0x58};