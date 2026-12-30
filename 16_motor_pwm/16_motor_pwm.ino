// Experiment 16: USB-only LED preview by default.
// Change to true only after checking the driver wiring and motor supply.
constexpr bool MOTOR_ENABLED = false;
constexpr int LED_PIN = 32, BUTTON_PIN = 14;
constexpr int PWMA_PIN = 27, IN1_PIN = 25, IN2_PIN = 26, STBY_PIN = 33;
constexpr unsigned long RUN_MS = 2000;
bool active = false, ready = false;
unsigned long started = 0, stopped = 0;

void stopTest() {
  digitalWrite(STBY_PIN, LOW);
  ledcWrite(LED_PIN, 0);
  if (MOTOR_ENABLED) ledcWrite(PWMA_PIN, 0);
  digitalWrite(IN1_PIN, LOW);
  digitalWrite(IN2_PIN, LOW);
  active = false;
  stopped = millis();
  Serial.println("STOP");
}

void setup() {
  pinMode(STBY_PIN, OUTPUT);
  digitalWrite(STBY_PIN, LOW);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  ready = ledcAttach(LED_PIN, 1000, 8);
  if (MOTOR_ENABLED) ready = ready && ledcAttach(PWMA_PIN, 1000, 8);
  if (!ready) {
    Serial.println("PWM setup failed");
    return;
  }
  stopTest();
  Serial.println(MOTOR_ENABLED ? "Motor A enabled" : "LED preview only");
  Serial.println("Send 1 / 2 / 3 for 40 / 60 / 80 percent. Send 0 or press button to stop.");
}

void loop() {
  if (!ready) return;
  bool held = digitalRead(BUTTON_PIN) == LOW;
  if (active && (held || millis() - started >= RUN_MS)) stopTest();
  if (!Serial.available()) return;
  int cmd = Serial.read();
  if (cmd == '0') { stopTest(); return; }
  if (cmd < '1' || cmd > '3') return;
  if (active || held || millis() - stopped < 500) {
    Serial.println("Wait for STOP, release button and wait 0.5 s");
    return;
  }
  int percent = 40 + 20 * (cmd - '1');
  int duty = 255 * percent / 100;
  if (!ledcWrite(LED_PIN, duty)) { stopTest(); return; }
  if (MOTOR_ENABLED) {
    digitalWrite(IN1_PIN, HIGH);
    digitalWrite(IN2_PIN, LOW);
    if (!ledcWrite(PWMA_PIN, duty)) { stopTest(); return; }
    digitalWrite(STBY_PIN, HIGH);
  }
  started = millis();
  active = true;
  Serial.printf("%s | PWM %d%% | 2 s\n", MOTOR_ENABLED ? "Motor A" : "LED", percent);
}
