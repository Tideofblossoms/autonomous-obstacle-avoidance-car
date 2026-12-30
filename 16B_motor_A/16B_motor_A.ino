// Experiment 16B. One unloaded motor on TB6612FNG channel A.
// USB serial only. Disconnect motor power before wiring or uploading.
constexpr int PWMA = 27, AIN1 = 25, AIN2 = 26, STBY = 33;
constexpr unsigned long RUN_MS = 2000, ARM_MS = 10000, REST_MS = 2000;
bool ready = false, running = false, armed = false;
unsigned long armedAt, startedAt, stoppedAt;

void disableMotor() {
  digitalWrite(STBY, LOW);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  if (ready && !ledcWrite(PWMA, 0)) ready = false;
  armed = running = false;
  stoppedAt = millis();
}

void reportStatus() {
  if (!ready) Serial.println("PWM ERROR | DISABLED");
  else if (running) Serial.println("RUNNING | 0 stops output");
  else if (armed) Serial.println("ARMED | 1=40% 2=60% 3=80% 0=cancel");
  else Serial.println("16B | DISARMED | STBY LOW | A to arm");
}

void setup() {
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, LOW);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  Serial.begin(115200);
  ready = ledcAttach(PWMA, 1000, 8);
  disableMotor();
  reportStatus();
}

void loop() {
  unsigned long now = millis();
  if (running && now - startedAt >= RUN_MS) {
    disableMotor();
    Serial.println("STOP | timer");
    reportStatus();
  }
  if (armed && now - armedAt >= ARM_MS) {
    armed = false;
    reportStatus();
  }
  if (!Serial.available()) return;
  int cmd = Serial.read();
  if (cmd == '\r' || cmd == '\n') return;
  if (cmd == '0') {
    disableMotor();
    Serial.println("STOP | manual");
    reportStatus();
    return;
  }
  if (cmd == '?' || running || !ready) {
    reportStatus();
    return;
  }
  if (cmd == 'A' || cmd == 'a') {
    if (now - stoppedAt < REST_MS) {
      Serial.println("Wait 2 s, then send A");
      return;
    }
    armed = true;
    armedAt = now;
    reportStatus();
    return;
  }
  if (!armed || cmd < '1' || cmd > '3') {
    armed = false;
    reportStatus();
    return;
  }
  armed = false;
  int percent = 40 + 20 * (cmd - '1');
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  if (!ledcWrite(PWMA, 255 * percent / 100)) {
    ready = false;
    disableMotor();
    reportStatus();
    return;
  }
  startedAt = millis();
  running = true;
  digitalWrite(STBY, HIGH);
  Serial.printf("RUN A | %d%% | 2 s | 0 stops output\n", percent);
}
