#include <PubSubClient.h>
#include <WiFi.h>
#include <time.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define BUILTIN_LED 2

const char* ssid = "TP-Link_C7F8";
const char* password = "71324197";
// const char* ssid = "Shelly";
// const char* password = "Matapancing888";
// const char* ssid = "ardi";
// const char* password = "yoiyoiyoi";
// const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_server = "test.mosquitto.org";
const char* serverUrl = "127.0.0.1:8000"; // Replace with your server's IP

WiFiClient espClient;
PubSubClient client(espClient);

int motor1Pin1 = 27;
int motor2Pin1 = 26;
int enable1Pin = 14;

const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 8;
int dutyCycle = 100; 

unsigned long motorLastRun = 0;
unsigned long motorRunDuration = 10000; 
unsigned long interval = 1000000;  
unsigned long second = 1000;
unsigned long currentMillis = millis();
bool motorRunning = false;          
unsigned long motorStartMillis = 0; 

int startHour = 6;  // Start at 6 AM
int stopHour = 23;  // Stop at 9 PM
int localHour;

bool hasNewSchedule = false; 

void setup() {
    setup_wifi();
    client.setServer(mqtt_server, 1883);
    client.setCallback(callback);

    setup_time();

    pinMode(motor1Pin1, OUTPUT);
    pinMode(motor2Pin1, OUTPUT);
    pinMode(enable1Pin, OUTPUT);

    digitalWrite(motor1Pin1, LOW);
    digitalWrite(motor2Pin1, LOW);
    // ledcWrite(pwmChannel, 0);

    // ledcSetup(pwmChannel, freq, resolution); 
    // ledcAttachPin(enable1Pin, pwmChannel);  
}


void loop() {
    currentMillis = millis();

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi disconnected. Reconnecting...");
        setup_wifi();
    }

    if (!client.connected()) {
        reconnect();
    }
    client.loop();

    static int lastPrintedHour = -1;

    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
        localHour = timeinfo.tm_hour;

        if (localHour != lastPrintedHour) {
            lastPrintedHour = localHour;
            Serial.println("Local Hour: " + String(localHour));
        }
    }

    if (localHour >= startHour && localHour < stopHour) {
        if (!motorRunning && (currentMillis - motorLastRun >= interval)) {
            motorRunning = true;
            motorStartMillis = currentMillis;
            startMotor();
            Serial.println("Motor started based on interval.");
        }

        if (motorRunning && (currentMillis - motorStartMillis >= motorRunDuration)) {
            motorRunning = false;
            motorLastRun = currentMillis; 
            stopMotor();
            Serial.println("Motor stopped after duration.");
        }
    } else {
        if (motorRunning) {
            motorRunning = false;
            stopMotor();
        }

        static unsigned long lastCheck = 0;
        if (currentMillis - lastCheck > 5000) {
            Serial.println("Motor is inactive due to time restrictions.");
            lastCheck = currentMillis;
        }
    }
}

