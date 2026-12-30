#include <Wire.h>
#include <VL53L0X.h>

// Bench experiment only. No motor outputs.
VL53L0X sensor;
bool ready = false;
unsigned long lastPoll = 0;
unsigned long lastSample = 0;
unsigned long lastReport = 0;
float rawCm = -1;
const char* statusText = "STARTING";

const int buttonPin = 14;
const int ledPin = 32;

enum CarState {
    OFF,
    FORWARD,
    STOP
};

CarState currentState = OFF;
bool systemOn = false;
float distanceCm = -1.0f;

int lastReading = HIGH;
int stableState = HIGH;

unsigned long lastChangeTime = 0;
const unsigned long debounceTime = 30;

bool ledState = false;
unsigned long lastBlinkTime = 0;
const unsigned long blinkInterval = 500;

const float STOP_DISTANCE = 20.0f;
const float GO_DISTANCE = 22.0f;

CarState decideState(bool systemOn, float distanceCm, CarState currentState) {
    if (!systemOn) {
        return OFF;
    }

    if (distanceCm < 0) {
        return STOP;
    }

    if (currentState == FORWARD) {
        if (distanceCm <= STOP_DISTANCE) {
            return STOP;
        }
        return FORWARD;
    } else {
        if (distanceCm >= GO_DISTANCE) {
            return FORWARD;
        }
        return STOP;
    }
}

void blinkLed() {
    unsigned long currentTime = millis();

    if (currentTime - lastBlinkTime >= blinkInterval) {
        lastBlinkTime = currentTime;
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
    }
}

void updateButton() {
    int reading = digitalRead(buttonPin);

    if (reading != lastReading) {
        lastChangeTime = millis();
    }

    if (millis() - lastChangeTime >= debounceTime) {
        if (reading != stableState) {
            stableState = reading;

            if (stableState == LOW) {
                systemOn = !systemOn;
            }
        }
    }

    lastReading = reading;
}

void executeState() {
    switch (currentState) {

        case OFF:
            ledState = false;
            digitalWrite(ledPin, LOW);
            break;

        case FORWARD:
            ledState = true;
            digitalWrite(ledPin, HIGH);
            break;

        case STOP:
            blinkLed();
            break;
    }
}

float calibrateDistance(float raw) {
    return 0.931059f * raw - 0.265535f;
}

void invalidate(const char* reason) {
    statusText = reason;
    distanceCm = -1;
    rawCm = -1;
}

void updateDistance() {
    if (!ready) return;
    unsigned long now = millis();
    if (now - lastPoll < 10) return;
    lastPoll = now;
    if (now - lastSample >= 350) invalidate("STALE");

    // Poll for a new measurement so the button stays responsive.
    uint8_t flags = sensor.readReg(VL53L0X::RESULT_INTERRUPT_STATUS);
    if (sensor.last_status != 0 || flags == 0xFF) {
        invalidate("I2C_ERROR");
        return;
    }
    if ((flags & 7) == 0) return;
    uint16_t mm = sensor.readRangeContinuousMillimeters();
    if (sensor.timeoutOccurred() || sensor.last_status != 0 || mm == 0 || mm >= 8190) {
        invalidate("READ_ERROR");
        return;
    }
    lastSample = millis();
    rawCm = mm / 10.0f;
    // Same display limits as Experiment 14. Unverified ranges request STOP.
    if (mm < 109 || mm > 540) {
        distanceCm = -1;
        statusText = "OUT_OF_RANGE";
        return;
    }
    distanceCm = calibrateDistance(rawCm);
    statusText = "OK";
}

void setup() {
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
    Serial.begin(115200);
    Wire.begin(SDA, SCL);
    sensor.setTimeout(500);
    Wire.beginTransmission(0x29);
    if (Wire.endTransmission() != 0 || !sensor.init()) {
        invalidate("INIT_FAILED_RESET");
        return;
    }
    sensor.setTimeout(50);
    sensor.startContinuous(100);
    ready = true;
    lastSample = millis();
}

void loop() {
    updateButton();
    updateDistance();
    CarState previous = currentState;
    currentState = decideState(systemOn, distanceCm, currentState);
    if (previous != currentState && currentState == STOP) {
        ledState = false;
        digitalWrite(ledPin, LOW);
        lastBlinkTime = millis();
    }
    executeState();

    if (previous != currentState || millis() - lastReport >= 300) {
        lastReport = millis();
        const char* name = currentState == OFF ? "OFF" :
                           currentState == FORWARD ? "FORWARD" : "STOP";
        Serial.printf("%lu ms | %s | %s", lastReport, name, statusText);
        if (rawCm >= 0) Serial.printf(" | Raw: %.1f cm", rawCm);
        if (distanceCm >= 0) Serial.printf(" | Corrected: %.2f cm", distanceCm);
        Serial.println();
    }
}
