#include "WiFi.h"
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Main setup.
  lcd.init();
  lcd.backlight();

  typeOutString("Initializing...", 100);
  delay(500);
}

void loop() {
  // Main loop.
  scanNetworks();
}


void typeOutString(String text, int wait) {
  for (int i = 0; i < text.length(); i++) {
    lcd.print(text[i]);
    delay(wait);
  }
}


void printTwoLines(int wait, String line0, String line1) {
  lcd.print(line0);
  lcd.setCursor(0, 1);
  lcd.print(line1);

  delay(wait * 1000);
  lcd.clear();
}


void displayNetworks(int foundNetworks) {
  for (int i = 0; i < foundNetworks; i++) {
    lcd.clear();

    typeOutString("Network " + String(i + 1) + "...", 100);
    delay(1000);
    lcd.clear();

    printTwoLines(2, "SSID:", String(WiFi.SSID(i)));
    printTwoLines(2, "RSSI:", String(WiFi.RSSI(i)));

    String encryptionType;
    switch (WiFi.encryptionType(i)) {
      case 0:
        encryptionType = "OPEN";
        break;
      case 1:
        encryptionType = "WEP";
        break;
      case 2:
        encryptionType = "WPA-PSK";
        break;
      case 3:
        encryptionType = "WPA2-PSK";
        break;
      case 4:
        encryptionType = "WPA-WPA2-PSK";
        break;
      case 5:
        encryptionType = "WPA2-ENTERPRISE";
        break;
      case 6:
        encryptionType = "WPA3-PSK";
        break;
      case 7:
        encryptionType = "WPA2-WPA3-PSK";
        break;
      case 8:
        encryptionType = "WAPI-PSK";
        break;
      case 9:
        encryptionType = "OWE";
        break;
      case 10:
        encryptionType = "WPA3-ENT-192";
        break;
      case 11:
        encryptionType = "WPA3-EXT-PSK";
        break;
      case 12:
        encryptionType = "MAX";
        break;
    }
    printTwoLines(2, "Encryption:", encryptionType);
  }
}


void scanNetworks() {
  lcd.clear();
  typeOutString("Scanning", 100);
  WiFi.scanNetworks(true);

  int scanResults = WiFi.scanComplete();
  while (scanResults == -1) {
    scanResults = WiFi.scanComplete();
    lcd.print(".");
    delay(750);
  }
  lcd.setCursor(0, 1);
  typeOutString("Found " + String(scanResults) + " APs.", 100);
  delay(1000);
  displayNetworks(scanResults);
}
