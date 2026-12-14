
#include <WiFi.h>
#include <ThingerESP32.h>
#include <DHT.h>

// Identitas perangkat Thinger.io
#define USERNAME "putu_ega"
#define DEVICE_ID "esp32_belajar"
#define DEVICE_CREDENTIAL "esp32_belajar"

// WiFi credentials
#define SSID "Baukkk"
#define PASSWORD "123456780"

// Pin ultrasonic sensor
#define TRIG_PIN 13
#define ECHO_PIN 12

// Pengaturan DHT11
#define DHTPIN 4
#define DHTTYPE DHT11

// Inisialisasi Thinger.io
ThingerESP32 thing(USERNAME, DEVICE_ID, DEVICE_CREDENTIAL);

// Inisialisasi DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  // Pengaturan pin ultrasonic
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Memulai sensor DHT11
  dht.begin();

  // Menghubungkan ESP32 ke WiFi
  thing.add_wifi(SSID, PASSWORD);

  // Resource untuk status sampah
  thing["status_sampah"] >> [](pson& out) {
    long duration = getUltrasonicDuration();
    long cm = microsecondsToCentimeters(duration);

    out["jarak_cm"] = cm;
    out["status"] = (cm <= 3) ? "Penuh" : "Belum Penuh";

    Serial.print("Jarak: ");
    Serial.print(cm);
    Serial.println(" cm");
  };

  // Resource untuk suhu
  thing["temperature"] >> [](pson& out) {
    float temp = dht.readTemperature();

    out = isnan(temp) ? -1 : temp;

    Serial.print("Suhu: ");
    Serial.print(temp);
    Serial.println(" °C");
  };

  // Resource untuk kelembaban
  thing["humidity"] >> [](pson& out) {
    float hum = dht.readHumidity();

    out = isnan(hum) ? -1 : hum;

    Serial.print("Kelembaban: ");
    Serial.print(hum);
    Serial.println(" %");
  };
}

void loop() {
  thing.handle();
  delay(500);
}

// Fungsi membaca sensor ultrasonic
long getUltrasonicDuration() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  return pulseIn(ECHO_PIN, HIGH, 30000);
}

// Fungsi mengubah durasi menjadi jarak centimeter
long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}
