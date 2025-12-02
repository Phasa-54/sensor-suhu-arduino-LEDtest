#include "DHT.h"

// Pin DHT11
#define DHTPIN 2
#define DHTTYPE DHT11

// Pin Output
#define ledHijau 5
#define ledKuning 6
#define relayPin 7   // IN relay

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(ledHijau, OUTPUT);
  pinMode(ledKuning, OUTPUT);
  pinMode(relayPin, OUTPUT);

  // Kondisi awal
  digitalWrite(ledHijau, LOW);
  digitalWrite(ledKuning, LOW);

  // Relay biasanya aktif LOW → HIGH = OFF
  digitalWrite(relayPin, HIGH);

  Serial.println("Monitoring Suhu DHT11 Dimulai...");
}

void loop() {
  // Baca suhu
  float suhu = dht.readTemperature();

  // Jika gagal baca sensor
  if (isnan(suhu)) {
    Serial.println("Gagal membaca dari sensor DHT11!");
    delay(2000);
    return;
  }

  // Tampilkan suhu
  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.println(" *C");

  // Reset LED setiap loop
  digitalWrite(ledHijau, LOW);
  digitalWrite(ledKuning, LOW);

  // ===== LOGIKA KONTROL SUHU =====
  if (suhu < 20) {
    // Normal
    digitalWrite(ledHijau, HIGH);
    digitalWrite(ledKuning, LOW);    // LED hijau ON
    digitalWrite(relayPin, LOW);   // Relay OFF
  }
  else if (suhu >= 20 && suhu <= 26) {
    // Waspada
    digitalWrite(ledKuning, HIGH);
    digitalWrite(ledHijau, LOW);   // LED kuning ON
    digitalWrite(relayPin, LOW);   // Relay OFF
  }
  else if (suhu >26) {
    // Suhu > 30 = Bahaya
    digitalWrite(ledHijau, LOW); 
    digitalWrite(ledKuning, LOW);  // LED kuning ON
    digitalWrite(relayPin, HIGH);    // Relay ON (aktif LOW)
  }

  delay(2000); // jeda aman untuk DHT11
}