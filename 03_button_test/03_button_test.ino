int lastState = HIGH;   

void setup() {
    Serial.begin(115200);
    pinMode(14, INPUT_PULLUP);
}

void loop() {
    int buttonState = digitalRead(14);

    if (buttonState != lastState) {        
        if (buttonState == LOW) {         
            Serial.println("PRESSED");
        } else {                           
            Serial.println("RELEASED");
        }
        lastState = buttonState;          
    }

    delay(200);                            
}