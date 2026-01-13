// Based on AUDAC-IMEO-Series-IR-Codes.pdf
// Protocol: NECext

#include <IRremote.hpp>

// Address
const uint16_t sAddress = 0xFF86; 

// Pin Definition
const int IR_SEND_PIN = 3;

const uint8_t CMD_POWER       = 0x1C;
const uint8_t CMD_AUX         = 0x10;
const uint8_t CMD_BLUETOOTH   = 0x29;
const uint8_t CMD_COAXIAL     = 0x24; // Used for Hotel Mode '6'
const uint8_t CMD_PAIR        = 0x2A; // Used for Hotel Mode '8'
const uint8_t CMD_VOL_DOWN    = 0x2B; // Used for Hotel Mode '0'

void setup() {
    Serial.begin(9600);
    
    IrSender.begin(IR_SEND_PIN); 
    
    Serial.println(F("--- AUDAC Remote ---"));
    Serial.println(F("BASIC COMMANDS:"));
    Serial.println(F("  P = Power"));
    Serial.println(F("  A = Select AUX"));
    Serial.println(F("  B = Select Bluetooth"));
    Serial.println(F(""));
    Serial.println(F("SECRET UNLOCK MENU (Follow Manual Instructions):"));
    Serial.println(F("  [L] = Lock/Unlock Input (Holds AUX for 5s)"));
    Serial.println(F("  [K] = Kill/Enable Bluetooth (Holds BT for 5s)"));
    Serial.println(F("  [S] = Toggle Auto-Standby (Holds Power for 5s)"));
    Serial.println(F("  [H] = Disable Hotel Mode (Sends Code 0826)"));
}

void loop() {
    if (Serial.available() > 0) {
        char key = toupper(Serial.read());
        
        // Clear buffer
        while(Serial.available() > 0) Serial.read();

        switch (key) {
            case 'P': quickSend(CMD_POWER, "Power"); break;
            case 'A': quickSend(CMD_AUX, "AUX"); break;
            case 'B': quickSend(CMD_BLUETOOTH, "Bluetooth"); break;

            case 'L': 
                Serial.println(F("Locking/Unlocking AUX Input... (Holding 5s)"));
                holdCommand(CMD_AUX, 5500); 
                break;

            case 'K':
                Serial.println(F("Disabling/Enabling Bluetooth... (Holding 5s)"));
                Serial.println(F("NOTE: Ensure unit is in STANDBY first!"));
                holdCommand(CMD_BLUETOOTH, 5500);
                break;

            case 'S':
                Serial.println(F("Toggling Auto-Standby... (Holding 5s)"));
                Serial.println(F("NOTE: Ensure unit is in STANDBY first!"));
                holdCommand(CMD_POWER, 5500);
                break;

            case 'H':
                Serial.println(F("Disabling Hotel Mode (Code: 0826)..."));
                Serial.println(F("Sending 0 (Vol-)..."));
                IrSender.sendNEC(sAddress, CMD_VOL_DOWN, 0); delay(500);
                Serial.println(F("Sending 8 (Pair)..."));
                IrSender.sendNEC(sAddress, CMD_PAIR, 0);     delay(500);
                Serial.println(F("Sending 2 (BT)..."));
                IrSender.sendNEC(sAddress, CMD_BLUETOOTH, 0); delay(500);
                Serial.println(F("Sending 6 (Coax)..."));
                IrSender.sendNEC(sAddress, CMD_COAXIAL, 0);   delay(500);
                Serial.println(F("Done. Red LED should flash 3 times if successful."));
                break;
        }
    }
}

void quickSend(uint8_t command, String name) {
    Serial.print("Sending: "); Serial.println(name);
    IrSender.sendNEC(sAddress, command, 0);
}

void holdCommand(uint8_t command, int durationMs) {
    unsigned long startTime = millis();
    
    // Send the command repeatedly for the duration
    while (millis() - startTime < durationMs) {
        IrSender.sendNEC(sAddress, command, 0);
        delay(40); // Small delay between IR frames
    }
    Serial.println(F("Finished holding."));
}