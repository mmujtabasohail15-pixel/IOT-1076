#include <Arduino.h>
#include <WiFi.h>

// WiFi credentials
const char* ssid = "Asad";
const char* password = "123456789";

// Static IP configuration
IPAddress local_IP(192, 168, 1, 200);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("Connecting to WiFi...");

  // Set ESP32 to Station mode
  WiFi.mode(WIFI_STA);

  // Configure Static IP before connecting
  if (!WiFi.config(local_IP, gateway, subnet,
                   primaryDNS, secondaryDNS)) {
    Serial.println("Static IP Configuration Failed!");
    return;
  }

  // Connect to WiFi
  WiFi.begin(ssid, password);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected Successfully!");

  // Display network configuration
  Serial.println("\nNetwork Configuration:");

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

void loop() {
  // Connection is handled in setup()
}