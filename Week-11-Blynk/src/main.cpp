#define BLYNK_TEMPLATE_ID "TMPL6hxGXLSCD"
#define BLYNK_TEMPLATE_NAME "DHT"
#define BLYNK_AUTH_TOKEN "9YBo0qV33-wcS3igAEAZQqGu9lj4Cj9q"

#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi (hotspot)
char ssid[] = "tamiach";
char pass[] = "123tamia";

// Blynk server (region ke mutabiq badal sakte hain, jaise "blr1.blynk.cloud")
const char* blynkServer = "blynk.cloud";
const int blynkPort = 80;

// DHT22
#define DHT_PIN 19
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 21
#define OLED_SCL 22
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

BlynkTimer timer;
unsigned long lastReconnect = 0;

// OLED par chhota message dikhane ka function
void showMessage(const char* line1, const char* line2 = "") {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 10);
    display.println(line1);
    display.println(line2);
    display.display();
}

// Sensor read + OLED + Blynk
void sendSensorData() {
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
        Serial.println("DHT22 reading failed!");
        return;
    }

    Serial.println("----------------------");
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // OLED
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("ESP32 IoT Monitor");
    display.drawLine(0, 12, 128, 12, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.print("Temperature: ");
    display.print(temperature, 1);
    display.println(" C");

    display.setCursor(0, 38);
    display.print("Humidity: ");
    display.print(humidity, 1);
    display.println(" %");

    display.setCursor(0, 54);
    display.print(Blynk.connected() ? "Blynk: Online" : "Blynk: Offline");

    display.display();

    // Blynk (sirf tab bhejein jab connected ho)
    if (Blynk.connected()) {
        Blynk.virtualWrite(V0, temperature);
        Blynk.virtualWrite(V1, humidity);
        Serial.println("Data sent to Blynk Cloud");
    } else {
        Serial.println("Blynk offline, data nahi bheja");
    }
}

void setup() {
    Serial.begin(115200);
    delay(500);

    dht.begin();
    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED initialization failed!");
        while (true) delay(1000);
    }

    showMessage("Connecting to WiFi...");

    // Step 1: WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pass);

    Serial.print("WiFi connect ho raha hai");
    int tries = 0;
    while (WiFi.status() != WL_CONNECTED && tries < 40) {   // 20 second
        delay(500);
        Serial.print(".");
        tries++;
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("WiFi OK, IP: ");
        Serial.println(WiFi.localIP());
        showMessage("WiFi OK", "Blynk connect...");

        // Step 2: Blynk
        Blynk.config(BLYNK_AUTH_TOKEN, blynkServer, blynkPort);
        if (Blynk.connect(10000)) {
            Serial.println("Connected to Blynk Cloud!");
            showMessage("WiFi OK", "Blynk OK");
        } else {
            Serial.println("Blynk connect nahi hua");
            showMessage("WiFi OK", "Blynk FAIL");
        }
    } else {
        Serial.println("WiFi connect nahi hua");
        showMessage("WiFi FAIL", "Hotspot check karein");
    }

    delay(2000);
    timer.setInterval(2000L, sendSensorData);
}

void loop() {
    if (WiFi.status() == WL_CONNECTED) {
        if (Blynk.connected()) {
            Blynk.run();
        } else if (millis() - lastReconnect > 10000) {
            // Har 10 second baad dobara try
            lastReconnect = millis();
            Serial.println("Blynk dobara connect ho raha hai...");
            Blynk.connect(5000);
        }
    } else if (millis() - lastReconnect > 10000) {
        lastReconnect = millis();
        Serial.println("WiFi dobara connect ho raha hai...");
        WiFi.disconnect();
        WiFi.begin(ssid, pass);
    }

    timer.run();
}