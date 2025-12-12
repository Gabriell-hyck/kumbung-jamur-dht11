// Program Arduino: Penyiraman Otomatis berdasarkan Suhu (DHT11)
// - Sensor suhu & kelembapan DHT11 di pin D2
// - Relay/pompa air di pin D8
//
// Wiring umum DHT11 (modul 3-pin/4-pin):
//   - VCC  -> 5V
//   - GND  -> GND
//   - DATA -> D2
//
// Wiring umum relay pompa (modul relay):
//   - IN   -> D8
//   - VCC  -> 5V
//   - GND  -> GND
//   - Kontak relay (NO/COM) ke pompa + sumber daya sesuai spesifikasi pompa
//
// Pastikan kamu sudah install library:
//   "DHT sensor library" (misalnya Adafruit) lewat Library Manager.

#include <DHT.h>

const int DHT_PIN         = 2;   // Pin DATA sensor DHT11 (digital 2)
const int RELAY_POMPA_PIN = 8;   // Pin digital untuk mengontrol relay/pompa

#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// Ambang batas suhu dalam °C
const float BATAS_SUHU = 30.0;   // Jika suhu > 30°C, pompa MENYALA

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_POMPA_PIN, OUTPUT);

  // Pompa mati di awal
  digitalWrite(RELAY_POMPA_PIN, LOW);

  dht.begin();

  Serial.println("Sistem penyiraman otomatis (DHT11) siap.");
}

void loop() {
  // Baca kelembapan (%) dan suhu (°C) dari DHT11
  float kelembapan = dht.readHumidity();
  float suhu       = dht.readTemperature(); // default Celcius

  // Cek apakah pembacaan valid
  if (isnan(kelembapan) || isnan(suhu)) {
    Serial.println("Gagal membaca dari sensor DHT11!");
    delay(2000);
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" °C | Kelembapan: ");
  Serial.print(kelembapan);
  Serial.println(" %");

  // Logika penyiraman otomatis berbasis suhu
  if (suhu > BATAS_SUHU) {
    // Suhu di atas ambang -> pompa menyala
    digitalWrite(RELAY_POMPA_PIN, HIGH);
    Serial.println("Pompa: MENYALA (suhu di atas batas)");
  } else {
    // Suhu di bawah/sama dengan ambang -> pompa mati
    digitalWrite(RELAY_POMPA_PIN, LOW);
    Serial.println("Pompa: MATI (suhu aman)");
  }

  // Jeda antar pembacaan
  delay(2000); // 2 detik
}