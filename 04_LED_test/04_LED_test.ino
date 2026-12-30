void setup() {
    pinMode(32, OUTPUT);
}

void loop() {
    digitalWrite(32, HIGH);
    delay(1000);

    digitalWrite(32, LOW);
    delay(1000);
}