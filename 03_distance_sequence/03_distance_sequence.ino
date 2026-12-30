const char* decideAction(float distanceCm) {
  if (distanceCm == -1) {
    return "STOP: NO READING";
  }
  if (distanceCm <= 20) {
    return "STOP";
  }
  return "FORWARD";
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  const float readings[] = {30, 21, 20, 19, -1, 18, 25, 19.9f, 20.0f, 20.1f};

  for (float distanceCm : readings) {
    Serial.print("Distance: ");
    Serial.print(distanceCm);
    Serial.print(" -> ");
    Serial.println(decideAction(distanceCm));
    delay(2000);
  }

  Serial.println("--- Next round ---");
}