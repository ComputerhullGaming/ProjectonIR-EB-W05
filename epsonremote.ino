
#include <Arduino.h>          // Core Arduino functions and data types
#include "TinyIRSender.hpp"   // TinyIR library for transmitting infrared signals

#define IR_SEND_PIN 10        // Arduino pin connected to the IR LED
#define STATUS_LED LED_BUILTIN // Built-in status LED (D13 on Uno)

struct IRCommand {             // Defines the structure of an IR command
    const char* name;          // Text name used to identify the command
    uint16_t address;   // 16-bit NEC address
    uint8_t code;              // 8-bit NEC command code
};

const IRCommand commands[] = { // Lookup table mapping text names to IR codes. All commands here tested and functioning on EB-W05 unless noted otherwise.
    {"TOGGLE", 0x5583, 0x90},           // Power toggle
    {"ON",     0x5583, 0x7F},           // Discrete power on
    {"OFF",    0x5583, 0x91},           //Discrete power off
    {"SEARCH", 0x5583, 0x8C},           // Source search
    {"HDMI",   0x5583, 0xCE},           // Source HDMI
    {"VIDEO",  0x5583, 0x70},           // Source AV/HDMI toggle (switches to either hdmi or AV, like a rollover value.)
    {"USB",    0x5583, 0x76},           // Source USB A/B
    {"LAN",    0x5583, 0x74},           // Source LAN
    {"VGA",    0x5583, 0x94},           // Source VGA
    {"MUTE",   0x5583, 0x93},           // A/V mute
    {"FREEZE", 0x5583, 0x92},           // Freeze image
    {"MENU",   0x5583, 0x9A},           // Open menu
    {"ESC",    0x5583, 0x84},           // Escape / exit menu
    {"UP",     0x5583, 0xB0},           // Menu Up
    {"DOWN",   0x5583, 0xB2},           // Menu Down
    {"LEFT",   0x5583, 0xB3},           // Menu Left
    {"RIGHT",  0x5583, 0xB1},           // Menu Right
    {"OK",     0x5583, 0x85},           // Menu OK
};

void setup() {                 // Runs once when the Arduino starts
    Serial.begin(115200);      // Initialize serial communication at 115200 baud
    pinMode(IR_SEND_PIN, OUTPUT); // Configure IR LED pin as an output
    pinMode(STATUS_LED, OUTPUT);   // Configure built-in LED as an output
    digitalWrite(STATUS_LED, LOW); // Ensure status LED starts switched off

    Serial.println(F("Epson EB-W05 IR Serial remote")); // Print startup message
    Serial.print(F("IR output pin: "));
    Serial.println(IR_SEND_PIN); // Display configured IR pin
}

uint16_t sAddress = 0x5583;    // 16-bit Epson NEC extended protocol address
uint8_t sRepeats = 0;          // Number of additional IR repeat frames

void loop() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        command.toUpperCase();

        for (const auto& cmd : commands) {
            if (command == cmd.name) {
                Serial.print(F("Sending: "));
                Serial.println(cmd.name);

                digitalWrite(STATUS_LED, HIGH);
                sendExtendedNEC(IR_SEND_PIN, sAddress, cmd.code, sRepeats);
                digitalWrite(STATUS_LED, LOW);

                return;
            }
        }
        Serial.println(F("Unknown command"));
    }
}
