const int buttonPin = 14;
const int ledPin = 32;

int pressCount = 0;
bool ledState = false;
int lastReading = HIGH;
int stableState = HIGH;

unsigned long lastChangeTime = 0;
const unsigned long debounceTime = 30;

void setup() {
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledPin, OUTPUT);
    Serial.begin(115200);
}

void loop() {
    int reading = digitalRead(buttonPin);

    // 信号发生变化，重新计时
    if (reading != lastReading) {
        lastChangeTime = millis();
    }

    // 判断信号是否已经稳定30ms
    if (millis() - lastChangeTime >= debounceTime) {

        // 确认稳定状态发生变化
        if (reading != stableState) {
            stableState = reading;

            // 只在确认按下时切换LED
            if (stableState == LOW) {
                ledState = !ledState;
                pressCount++;
                digitalWrite(ledPin, ledState);

                Serial.print("Count: ");
                Serial.print(pressCount);
                Serial.print("  LED: ");
                Serial.println(ledState ? "ON" : "OFF");
            }
        }
    }

    lastReading = reading;
}