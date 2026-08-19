#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
#define GAS_PIN 34
#define WATER_PIN 35
#define ELECTRIC_PIN 32
#define RED_LED 25
#define YELLOW_LED 26
#define GREEN_LED 27
#define BUZZER 23

Adafruit_MPU6050 mpu;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  
  pinMode(GAS_PIN, INPUT);
  pinMode(WATER_PIN, INPUT);
  pinMode(ELECTRIC_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  // Turn off everything initially
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);
  
  dht.begin();
  
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while(1);
  }
  
  Serial.println("=== NDRF STRUCTURE SAFETY TOOL ===");
  delay(1000);
}

void loop() {
  // Read all sensors
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int gas = analogRead(GAS_PIN);
  int water = analogRead(WATER_PIN);
  int electric = analogRead(ELECTRIC_PIN);
  
  sensors_event_t a, g, temp_mpu;
  mpu.getEvent(&a, &g, &temp_mpu);

  // Calculate tilt angle (more intuitive than raw acceleration)
  float tiltX = atan2(a.acceleration.x, sqrt(a.acceleration.y*a.acceleration.y + a.acceleration.z*a.acceleration.z)) * 180/PI;
  float tiltY = atan2(a.acceleration.y, sqrt(a.acceleration.x*a.acceleration.x + a.acceleration.z*a.acceleration.z)) * 180/PI;

  // Calculate safety score (0-100) - FIXED LOGIC
  int safety = 100;
  
  // Gas hazard (0-30 points)
  if (gas > 2000) safety -= 30;
  else if (gas > 1000) safety -= 15;
  
  // Temperature hazard (0-25 points)
  if (temp > 45) safety -= 25;
  else if (temp > 35) safety -= 10;
  
  // Humidity hazard (0-15 points)
  if (hum > 85) safety -= 15;
  else if (hum > 70) safety -= 5;
  
  // Water hazard (0-20 points)
  if (water > 3000) safety -= 20;
  else if (water > 1500) safety -= 10;
  
  // Electrical hazard (0-20 points)
  if (electric > 3000) safety -= 20;
  else if (electric > 1500) safety -= 10;
  
  // Structural hazard (0-20 points)
  if (abs(tiltX) > 10 || abs(tiltY) > 10) safety -= 20;
  else if (abs(tiltX) > 5 || abs(tiltY) > 5) safety -= 10;
  
  // Ensure score doesn't go below 0
  if (safety < 0) safety = 0;

  // Display results
  Serial.println("\n📊 STRUCTURE ASSESSMENT:");
  Serial.printf("Temperature: %.1fC | Humidity: %.1f%%\n", temp, hum);
  Serial.printf("Gas: %d | Water: %d | Electric: %d\n", gas, water, electric);
  Serial.printf("Tilt X: %.1f° | Tilt Y: %.1f°\n", tiltX, tiltY);
  Serial.printf("Safety Score: %d/100\n", safety);

  // Hazard warnings
  if (gas > 1000) Serial.println("⚠ GAS HAZARD DETECTED");
  if (water > 1500) Serial.println("⚠ WATER HAZARD DETECTED");
  if (electric > 1500) Serial.println("⚠ ELECTRICAL HAZARD DETECTED");
  if (abs(tiltX) > 5 || abs(tiltY) > 5) Serial.println("⚠ STRUCTURAL TILT DETECTED");

  // Turn off all indicators first
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // Decision making
  if (safety >= 70) {
    Serial.println("✅ SAFE: Full rescue team can enter");
    digitalWrite(GREEN_LED, HIGH);
  } else if (safety >= 40) {
    Serial.println("🟡 CAUTION: Small team with protective gear");
    digitalWrite(YELLOW_LED, HIGH);
  } else {
    Serial.println("🔴 DANGER: Do not enter - Structure unstable");
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);  // Buzzer only in DANGER mode
  }

  delay(2000);
}
