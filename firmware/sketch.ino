// SafeStruct - Multi-Sensor Hazard Monitoring System
// ESP32 | SIH Project

#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <math.h>

// ---------- Sensor pins ----------
#define DHTPIN 15
#define DHTTYPE DHT22

#define GAS_PIN 34
#define WATER_PIN 35
#define ELECTRIC_PIN 32

// ---------- Output pins ----------
#define RED_LED 25
#define YELLOW_LED 26
#define GREEN_LED 27
#define BUZZER 23

// ---------- System states ----------
#define NORMAL 0
#define CAUTION 1
#define DANGER 2

Adafruit_MPU6050 mpu;
DHT dht(DHTPIN, DHTTYPE);

bool alarmActive = false;

// ---------- LED and buzzer control ----------
void setIndicators(int status) {

  digitalWrite(GREEN_LED, status == NORMAL);
  digitalWrite(YELLOW_LED, status == CAUTION);
  digitalWrite(RED_LED, status == DANGER);

  // Turn the buzzer on or off when the alarm state changes
  if (status == DANGER && !alarmActive) {
    tone(BUZZER, 1000);
    alarmActive = true;
  }
  else if (status != DANGER && alarmActive) {
    noTone(BUZZER);
    alarmActive = false;
  }
}

// ---------- Setup ----------
void setup() {

  Serial.begin(115200);

  pinMode(GAS_PIN, INPUT);
  pinMode(WATER_PIN, INPUT);
  pinMode(ELECTRIC_PIN, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  analogReadResolution(12);

  Wire.begin(21, 22);  // SDA, SCL
  dht.begin();

  // Check MPU6050 connection
  if (!mpu.begin()) {
    Serial.println("ERROR: MPU6050 not found");

    setIndicators(DANGER);

    while (1) {
      delay(1000);
    }
  }

  Serial.println("=== SAFESTRUCT MONITORING SYSTEM ===");

  delay(2000);
}

// ---------- Main loop ----------
void loop() {

  // 1. Read temperature and humidity
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  // Check sensor failure
  if (isnan(temp) || isnan(hum)) {
    Serial.println("SENSOR FAULT: DHT22");
    setIndicators(DANGER);
    delay(2000);
    return;
  }

  // 2. Read analog inputs
  int gas = analogRead(GAS_PIN);
  int water = analogRead(WATER_PIN);
  int electric = analogRead(ELECTRIC_PIN);

  // 3. Read acceleration from MPU6050
  sensors_event_t a, g, mpuTemp;
  mpu.getEvent(&a, &g, &mpuTemp);

  float ax = a.acceleration.x;
  float ay = a.acceleration.y;
  float az = a.acceleration.z;

  // Calculate tilt angles in degrees
  float tiltX = atan2(ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

  float tiltY = atan2(ay, sqrt(ax * ax + az * az)) * 180.0 / PI;

  // Maximum absolute tilt angle
  float tilt = max(fabsf(tiltX), fabsf(tiltY));

  // 4. Calculate weighted condition score
  int score = 100;

  // Gas hazard
  if (gas > 2000)
    score -= 30;
  else if (gas > 1000)
    score -= 15;

  // Temperature hazard
  if (temp > 45)
    score -= 25;
  else if (temp > 35)
    score -= 10;

  // Humidity hazard
  if (hum > 85)
    score -= 15;
  else if (hum > 70)
    score -= 5;

  // Water hazard
  if (water > 3000)
    score -= 20;
  else if (water > 1500)
    score -= 10;

  // Electrical hazard
  if (electric > 3000)
    score -= 20;
  else if (electric > 1500)
    score -= 10;

  // Structural tilt
  if (tilt > 10)
    score -= 20;
  else if (tilt > 5)
    score -= 10;

  // Keep score within 0 to 100
  score = constrain(score, 0, 100);

  // 5. Check severe hazard conditions
  bool severeHazard = gas > 2000 ||
                      temp > 45 ||
                      hum > 85 ||
                      water > 3000 ||
                      electric > 3000 ||
                      tilt > 10;

  // 6. Determine system status
  int status;

  if (severeHazard || score < 40)
    status = DANGER;
  else if (score < 100)
    status = CAUTION;
  else
    status = NORMAL;

  // Update LEDs and buzzer
  setIndicators(status);

  // 7. Display sensor readings
  Serial.println("\n--------------------------------");
  Serial.println("SAFESTRUCT - SENSOR READINGS");
  Serial.println("--------------------------------");

  Serial.printf("Temperature : %.1f C\n", temp);
  Serial.printf("Humidity    : %.1f %%\n", hum);
  Serial.printf("Gas         : %d\n", gas);
  Serial.printf("Water       : %d\n", water);
  Serial.printf("Electrical  : %d\n", electric);
  Serial.printf("Tilt X      : %.1f deg\n", tiltX);
  Serial.printf("Tilt Y      : %.1f deg\n", tiltY);
  Serial.printf("Score       : %d/100\n", score);

  // Display individual hazard warnings
  if (gas > 1000)
    Serial.println("WARNING: Gas hazard");

  if (temp > 35)
    Serial.println("WARNING: High temperature");

  if (hum > 70)
    Serial.println("WARNING: High humidity");

  if (water > 1500)
    Serial.println("WARNING: Water hazard");

  if (electric > 1500)
    Serial.println("WARNING: Electrical hazard");

  if (tilt > 5)
    Serial.println("WARNING: Structural tilt");

  // Display final system status
  if (status == DANGER)
    Serial.println("STATUS: DANGER");
  else if (status == CAUTION)
    Serial.println("STATUS: CAUTION");
  else
    Serial.println("STATUS: NORMAL");

  Serial.println("--------------------------------");

  delay(2000);
}
