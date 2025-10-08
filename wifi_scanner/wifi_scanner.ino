#include "WiFi.h"

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  Serial.println("Initializing...");
}

void loop() {
  // put your main code here, to run repeatedly:
  scanNetworks();
  Serial.println();
  delay(10000);
}

void scanNetworks() {
  Serial.println("Scanning Networks:");

  int numNetworks = WiFi.scanNetworks();
  String netScanResults = "Found " + String(numNetworks) + " networks.";
  Serial.println(netScanResults);

  Serial.println("--[ Networks ]--");
  for (int i = 0; i < numNetworks; i++) {
    Serial.print("[SSID]:");
    Serial.print(WiFi.SSID(i));
    Serial.print(" [RSSI]:");
    Serial.print(WiFi.RSSI(i));
    Serial.print(" [Encryption]:");

    String encryptionType = "";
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
    Serial.println(encryptionType);
  }
}
