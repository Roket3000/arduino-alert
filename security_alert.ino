/*
  Arduino Smart Security Alert System
  ------------------------------------
  Features:
    - Detects motion using a PIR (Passive Infrared) sensor
    - Triggers a buzzer and flashing LED when motion is detected
    - Optional arm/disarm switch so you can turn detection on/off
    - Status LED shows whether the system is armed

  Hardware:
    - Arduino Uno/Nano
    - PIR Motion Sensor (OUT -> D2)
    - Buzzer (D8)
    - Alert LED (D7)
    - Status LED (D6) - lit when armed
    - Arm/Disarm push button or switch (D4, uses internal pull-up)

  Notes:
    - Most PIR sensors need 30-60 seconds to "warm up" after power-on
      before readings stabilize. The code waits for this automatically.
*/

const int PIR_PIN     = 2;
const int BUZZER_PIN  = 8;
const int ALERT_LED   = 7;
const int STATUS_LED  = 6;
const int ARM_BUTTON  = 4;

const unsigned long PIR_WARMUP_MS = 30000; // 30s sensor warm-up
const unsigned long ALERT_DURATION_MS = 5000; // how long alert stays on after motion

bool armed = true;
bool lastButtonState = HIGH;
unsigned long alertUntil = 0;

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(ALERT_LED, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(ARM_BUTTON, INPUT_PULLUP);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(ALERT_LED, LOW);

  Serial.println("PIR sensor warming up...");
  unsigned long start = millis();
  while (millis() - start < PIR_WARMUP_MS) {
    // Blink status LED slowly during warm-up
    digitalWrite(STATUS_LED, (millis() / 500) % 2);
  }
  Serial.println("System ready.");
}

void loop() {
  handleArmButton();
  digitalWrite(STATUS_LED, armed ? HIGH : LOW);

  if (armed) {
    int motion = digitalRead(PIR_PIN);

    if (motion == HIGH) {
      Serial.println("Motion detected! Alert triggered.");
      alertUntil = millis() + ALERT_DURATION_MS;
    }

    if (millis() < alertUntil) {
      triggerAlert();
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(ALERT_LED, LOW);
    }
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(ALERT_LED, LOW);
  }
}

// Checks the arm/disarm button (active LOW due to INPUT_PULLUP) and toggles state on press
void handleArmButton() {
  bool currentState = digitalRead(ARM_BUTTON);

  if (currentState == LOW && lastButtonState == HIGH) {
    armed = !armed;
    Serial.println(armed ? "System ARMED" : "System DISARMED");
    delay(50); // simple debounce
  }

  lastButtonState = currentState;
}

// Sounds buzzer and flashes LED
void triggerAlert() {
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(ALERT_LED, HIGH);
  delay(150);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(ALERT_LED, LOW);
  delay(150);
}
