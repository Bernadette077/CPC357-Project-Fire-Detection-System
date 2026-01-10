#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include <DHT.h>
#include <TinyGPS++.h> 
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// --- Credentials & Configuration ---
#define WIFI_SSID "Network Error"
#define WIFI_PASSWORD "Cat123!7"
#define API_KEY "AIzaSyBnHWACIq-HES_USXmR5Q6SRhDLvlIVJG0"
#define DATABASE_URL "smart-fire-detection-sys-38ddd-default-rtdb.firebaseio.com" 

// --- Pin Assignments ---
const int flamePins[] = {A0, A1, A2, A3, A5}; // Array for 5 flame sensors
const int numSensors = 5;
const int mq5Pin = A6;    // Smoke/Gas sensor
const int pirPin = 42;    // Motion sensor
#define DHTPIN 4          // Temp & Humidity sensor
#define DHTTYPE DHT11 
#define RXD2 16           // GPS Communication pins
#define TXD2 15

const int buzzerPin = A7; 
const int redLed = 21;    
const int yellowLed = 14; 

// --- Object Initializations ---
DHT dht(DHTPIN, DHTTYPE);
TinyGPSPlus gps; 
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2); // Start GPS Serial

  // Initialize hardware pins
  pinMode(buzzerPin, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(pirPin, INPUT);
  for (int i = 0; i < numSensors; i++) pinMode(flamePins[i], INPUT);
  pinMode(mq5Pin, INPUT);

  dht.begin();

  // Connect to Local Network
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Firebase Authentication & Config
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("Firebase Auth Success!");
  }

  config.token_status_callback = tokenStatusCallback; 
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // 1. Process GPS Data
  while (Serial2.available() > 0) gps.encode(Serial2.read());

  // 2. Read Environmental Data
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int smokeValue = analogRead(mq5Pin);
  int motion = digitalRead(pirPin);
  
  // Check all flame sensors and count active triggers
  FirebaseJson fireSensors;
  int fireCount = 0;
  for (int i = 0; i < numSensors; i++) {
    int val = digitalRead(flamePins[i]);
    if (val == HIGH) fireCount++; 
    fireSensors.set("S" + String(i + 1), val);
  }

  // 3. Multi-Sensor Logic (Determining Threat Level)
  String status = "SAFE";
  
  // DANGER: High heat, high smoke, and multiple flame sensors triggered
  if (fireCount >= 3 && smokeValue >= 500 && t > 33) {
    status = "DANGER";
    digitalWrite(redLed, HIGH); 
    tone(buzzerPin, 2500); 
  } 
  // WARNING: Moderate threat based on flame sensors
  else if (fireCount >= 2) {
    status = "WARNING";
    digitalWrite(yellowLed, HIGH);
    tone(buzzerPin, 1500); 
    delay(800); 
    noTone(buzzerPin);
    digitalWrite(yellowLed, LOW);
  } 
  // SAFE: No significant heat or flame detected
  else {
    status = "SAFE";
    digitalWrite(redLed, LOW); 
    noTone(buzzerPin);
  }

  // 4. Update Firebase (Live Dashboard Data)
  if (Firebase.ready()) {
    FirebaseJson json;
    json.set("temp", isnan(t) ? 0 : t);
    json.set("hum", isnan(h) ? 0 : h);
    json.set("smoke", smokeValue);
    json.set("status", status);
    json.set("motion", motion); 
    json.set("sensors", fireSensors); 
    json.set("timestamp/.sv", "timestamp"); // Server-side time sync

    // Attach GPS coordinates; use defaults if signal is lost
    if (gps.location.isValid()) {
      json.set("lat", gps.location.lat());
      json.set("lng", gps.location.lng());
    } else {
      json.set("lat", 5.356128); 
      json.set("lng", 100.295650);
    }
    
    Firebase.RTDB.setJSON(&fbdo, "/current_status", &json);
  }

  // 5. Incident History (Only logs once per DANGER event)
  static String lastStatus = "";
  if (status == "DANGER" && lastStatus != "DANGER") {
    FirebaseJson log;
    log.set("temp", t);
    log.set("smoke", smokeValue);
    log.set("timestamp/.sv", "timestamp"); 
    
    // Push adds a new entry to the 'history' list with a unique ID
    if (Firebase.RTDB.pushJSON(&fbdo, "/history", &log)) {
      Serial.println("--- ALERT LOGGED TO CLOUD ---");
    }
  }
  lastStatus = status;

  delay(2000); // 2-second sampling rate
}
