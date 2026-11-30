#include <Arduino.h>
#include <WiFi.h>


const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";


IPAddress staticIP(10, 10, 0, 200);
IPAddress gateway(10, 10, 0, 2);
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4); 

void printNetworkConfiguration() {
  Serial.println("Network Configuration:");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet Mask: ");
  Serial.println(WiFi.subnetMask());
  Serial.print("Primary DNS: ");
  Serial.println(WiFi.dnsIP(0));
  Serial.print("Secondary DNS: ");
  Serial.println(WiFi.dnsIP(1));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

 
  WiFi.mode(WIFI_STA);

  
  if (!WiFi.config(staticIP, gateway, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration failed!");
  }


  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  
  unsigned long startAttemptTime = millis();
  const unsigned long timeoutMs = 20000;

  while (WiFi.status() != WL_CONNECTED && (millis() - startAttemptTime) < timeoutMs) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

 
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi Connected Successfully!");
    printNetworkConfiguration();
  } else {
    Serial.println("Failed to connect to WiFi within timeout.");
    Serial.print("Current WiFi Status Code: ");
    Serial.println(WiFi.status());
  }
}

void loop() {
  delay(1000);
}