#define BLYNK_TEMPLATE_ID "TMPL6HqmGjUKU"
#define BLYNK_TEMPLATE_NAME "Monitoring Kipas Otomatis"
#define BLYNK_AUTH_TOKEN "NEAYbKvdf3RiBHotyDElUUGeV9jVq_-S"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Status manual dari Switch Blynk
int manualControl = 0;

// Menerima data dari Switch V3
BLYNK_WRITE(V3)
{
  manualControl = param.asInt();

  if (manualControl == 1)
  {
    digitalWrite(LED_PIN, HIGH);
    Blynk.virtualWrite(V2, 1);
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
    Blynk.virtualWrite(V2, 0);
  }
}

void sendSensor()
{
  float suhu = dht.readTemperature();
  float kelembaban = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembaban))
  {
    Serial.println("Gagal membaca DHT22");
    return;
  }

  // Kirim ke Blynk
  Blynk.virtualWrite(V0, suhu);
  Blynk.virtualWrite(V1, kelembaban);

  // Jika switch manual OFF, gunakan mode otomatis
  if (manualControl == 0)
  {
    if (suhu > 30)
    {
      digitalWrite(LED_PIN, HIGH);
      Blynk.virtualWrite(V2, 1);
    }
    else
    {
      digitalWrite(LED_PIN, LOW);
      Blynk.virtualWrite(V2, 0);
    }
  }

  Serial.print("Suhu: ");
  Serial.print(suhu);
  Serial.print(" C | Kelembaban: ");
  Serial.print(kelembaban);
  Serial.println(" %");
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  timer.setInterval(2000L, sendSensor);
}

void loop()
{
  Blynk.run();
  timer.run();
}