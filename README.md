# 🚨 NDRF Structure Safety Assessment Tool (ESP32)

An IoT-enabled structural safety evaluation system designed for search and rescue operations (e.g., NDRF teams). Built on the **ESP32**, this tool monitors multi-hazard environmental parameters—including gas leaks, water levels, electrical hazard levels, ambient temperature/humidity, and structural tilt—to generate a real-time safety score (0–100) before rescue personnel enter damaged structures.

---

## 🛠️ Hardware Components & Pin Mapping

| Component | ESP32 Pin | Description |
| :--- | :--- | :--- |
| **DHT22** | GPIO 15 | Temperature & Humidity Sensor |
| **Gas Sensor** | GPIO 34 (Analog) | Detects combustible or toxic gas levels |
| **Water Level Sensor** | GPIO 35 (Analog) | Detects flooding / water presence |
| **Electrical Sensor** | GPIO 32 (Analog) | Detects current leakage / live wire hazards |
| **MPU6050 (I2C)** | SDA / SCL | Accelerometer & Gyroscope (Tilt Calculation) |
| **Red LED** | GPIO 25 | DANGER Indicator |
| **Yellow LED** | GPIO 26 | CAUTION Indicator |
| **Green LED** | GPIO 27 | SAFE Indicator |
| **Buzzer** | GPIO 23 | Audible Hazard Alarm |

---

## 📊 Safety Scoring & Logic Thresholds

The algorithm begins at a **100-point base score** and deducts points based on hazard severity:

* **Gas Hazard:** -15 to -30 pts (Triggered at > 1000 ADC)
* **Temperature Hazard:** -10 to -25 pts (Triggered at > 35°C)
* **Humidity Hazard:** -5 to -15 pts (Triggered at > 70%)
* **Water Hazard:** -10 to -20 pts (Triggered at > 1500 ADC)
* **Electrical Hazard:** -10 to -20 pts (Triggered at > 1500 ADC)
* **Structural Tilt:** -10 to -20 pts (Triggered when $|X|$ or $|Y|$ tilt exceeds 5°)

### Output Decision Modes

| Safety Score | Status | Indicator | Action Required |
| :--- | :--- | :--- | :--- |
| **70 – 100** | **SAFE** | Green LED | Full rescue team can safely enter |
| **40 – 69** | **CAUTION** | Yellow LED | Small team enters with protective gear |
| **0 – 39** | **DANGER** | Red LED + Buzzer | Do not enter; structure unstable |

---

## 💻 Simulation & Development

* **Platform:** Wokwi Simulator / Arduino IDE
* **Board:** ESP32 Dev Module
* **Baud Rate:** 115200 bps
* **Required Libraries:**
  * `Wire.h`
  * `Adafruit_MPU6050`
  * `Adafruit_Sensor`
  * `DHT sensor library`

---

## ✍️ Author
* **Varsha Verma** ([@varshaverma-22](https://github.com/varshaverma-22))
*
