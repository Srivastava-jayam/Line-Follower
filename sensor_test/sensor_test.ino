// Jayam Srivastava

const byte sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

void setup() {
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 8; i++) {
    Serial.print(analogRead(sensorPins[i]));
    Serial.print('\t');
  }
  Serial.println();
  delay(200);
}
