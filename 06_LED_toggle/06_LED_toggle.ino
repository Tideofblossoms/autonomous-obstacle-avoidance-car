const int buttonPin = 14;
const int ledPin = 32;

bool ledState = false;
int lastState = HIGH;

void setup() {
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledPin, OUTPUT);
}

void loop() {
    int buttonState = digitalRead(buttonPin);

    if (lastState == HIGH && buttonState == LOW) {
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
    }

    lastState = buttonState;

    delay(10);
}