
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
String inputBuffer = "";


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

void updateDistance() {
    while (Serial.available() > 0) {

        char c = Serial.read();

        if (c == '\n') {
            distanceCm = inputBuffer.toFloat();

            Serial.print("Distance: ");
            Serial.println(distanceCm);

            inputBuffer = "";
        }
        else if (c != '\r') {
            inputBuffer += c;
        }
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(buttonPin, INPUT_PULLUP);
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
}



void loop() {
    updateButton();
    updateDistance();
    currentState = decideState(systemOn, distanceCm, currentState);
    executeState();
}