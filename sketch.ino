
#define HIT_SENSOR 27
#define LED_PIN 25
#define BUZZER_PIN 26

unsigned long lastHitTime = 0;
const unsigned long debounceTime = 250;

int hitCount = 0;

void setup() {
  Serial.begin(115200);

  pinMode(HIT_SENSOR, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("ESP32 Hit Detection System Ready");
}

void loop() {

  int sensorValue = digitalRead(HIT_SENSOR);

  if (sensorValue == LOW) {

    unsigned long currentTime = millis();

    if (currentTime - lastHitTime > debounceTime) {

      hitCount++;
      lastHitTime = currentTime;

      Serial.print("HIT DETECTED! Count: ");
      Serial.println(hitCount);

      digitalWrite(LED_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);

      delay(100);

      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
    }
  }
}

