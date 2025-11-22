#include <Wire.h>
#include <WiFi.h>
#include <LiquidCrystal_I2C.h> // LCD library

// === LCD setup ===
LiquidCrystal_I2C lcd(0x27, 16, 2); // Address 0x27 check yours if not working

// === Wi-Fi Server Setup ===
WiFiServer server(4444);

void setup() {
    Serial.begin(9600);
    
    // LCD Initialization
    lcd.begin(); // Initialize LCD for Arduino-LiquidCrystal-I2C
    lcd.backlight(); // Turn on backlight
    lcd.clear(); // Clear screen
    lcd.setCursor(0, 0);
    lcd.print("Connecting WiFi");
    
    // Wi-Fi Connection
    WiFi.begin("EL BONI", "bound111");
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }
    
    server.begin();
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected");
    lcd.setCursor(0, 1);
    lcd.print("Ready for data");
}

void loop() {
    WiFiClient client = server.available();
    
    if (client && client.connected() && client.available()) {
        byte receivedData = client.read();
        
        // Extract flex sensor bits (first 5 bits)
        byte flexBits = receivedData & 0x1F; // Mask first 5 bits
        // Extract orientation bit (6th bit)
        byte orientation = (receivedData >> 5) & 0x01;
        
        String message = "";
        
        if (orientation == 1) { // Horizontal orientation
            if (flexBits == 0b11111) message = "LETTER A";
            else if (flexBits == 0b01111) message = "LETTER B";
            else if (flexBits == 0b00111) message = "LETTER C";
            else if (flexBits == 0b00100) message = "LETTER D";
            else if (flexBits == 0b00000) message = "LETTER E";
            else if (flexBits == 0b00110) message = "LETTER L";
            else if (flexBits == 0b01100) message = "LETTER U";
            else if (flexBits == 0b01101) message = "LETTER W";
            else if (flexBits == 0b10010) message = "LETTER Y";
            else message = "Unknown (H)";
        } else { // Vertical orientation
            if (flexBits == 0b11111) message = "MEMADOI";
            else if (flexBits == 0b00000) message = "ACHOUREI";
            else if (flexBits == 0b10110) message = "BINOM";
            else message = "Unknown (V)";
        }
        
        // Print to Serial Table
        char row[100];
        sprintf(row, "|    %05s    |    %3d    |    %d    | %-14s |", 
                String(flexBits, BIN).c_str(), flexBits, orientation, message.c_str());
        Serial.println(row);
        
        // === Print to LCD ===
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Gesture:");
        lcd.setCursor(0, 1);
        lcd.print(message);
    }
    
    delay(200);
}