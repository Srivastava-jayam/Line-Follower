// Jayam Srivastava

const byte sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const byte BIN1 = 4;
const byte BIN2 = 5;
const byte STBY = 6;
const byte AIN1 = 7;
const byte AIN2 = 8;
const byte PWMA = 9;
const byte PWMB = 10;
const byte LED = 13;

// measure the pack and change this before a run
const float BATTERY = 8.4;
const float MOTOR_MAX = 6.0;
const float LEFT_TRIM = 1.0;
const float RIGHT_TRIM = 1.0;
const float KP = 0.06;
const float KI = 0.0;
const float KD = 0.5;

const int BASE_SPEED = 150;
const int CORNER_SLOW = 70;
const int TURN_SPEED = 90;
const int CENTER = 3500;
const long I_LIMIT = 100000;
const unsigned long LOOP_TIME = 2000;
const unsigned long LOST_TIME = 3000;

int minVal[8];
int maxVal[8];
int lastError = 0;
long integral = 0;
unsigned long lastLoop = 0;
unsigned long lastSeen = 0;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);
  pinMode(LED, OUTPUT);
  drive(0, 0);
  digitalWrite(STBY, HIGH);
  delay(2000);
  digitalWrite(LED, HIGH);
  calibrate();
  digitalWrite(LED, LOW);

  if (!sensorsOk()) {
    digitalWrite(STBY, LOW);
    blinkError();
  }

  delay(1000);
  lastSeen = millis();
}

void loop() {
  if (micros() - lastLoop < LOOP_TIME) return;
  lastLoop = micros();

  int pos = readLine();
  if (pos < 0) {
    findLine();
    return;
  }
  lastSeen = millis();

  int error = pos - CENTER;
  integral = constrain(integral + error, -I_LIMIT, I_LIMIT);
  int turn = KP * error + KI * integral + KD * (error - lastError);
  lastError = error;

  int speed = BASE_SPEED - (long)CORNER_SLOW * abs(error) / CENTER;
  drive(speed + turn, speed - turn);
}

void calibrate() {
  for (int i = 0; i < 8; i++) {
    minVal[i] = 1023;
    maxVal[i] = 0;
  }
  sweep(TURN_SPEED, 400);
  sweep(-TURN_SPEED, 800);
  sweep(TURN_SPEED, 800);
  sweep(-TURN_SPEED, 800);
  sweep(TURN_SPEED, 400);
  drive(0, 0);
}

void sweep(int speed, unsigned long ms) {
  unsigned long start = millis();
  drive(speed, -speed);
  while (millis() - start < ms) {
    for (int i = 0; i < 8; i++) {
      int value = analogRead(sensorPins[i]);
      minVal[i] = min(minVal[i], value);
      maxVal[i] = max(maxVal[i], value);
    }
  }
}

bool sensorsOk() {
  for (int i = 0; i < 8; i++) {
    if (maxVal[i] - minVal[i] < 100) return false;
  }
  return true;
}

// 0 = left, 7000 = right, -1 = no line
int readLine() {
  long sum = 0;
  long total = 0;
  bool found = false;
  for (int i = 0; i < 8; i++) {
    int raw = analogRead(sensorPins[i]);
    long value = map(raw, minVal[i], maxVal[i], 0, 1000);
    value = constrain(value, 0, 1000);
    if (value > 250) found = true;
    if (value > 60) {
      sum += value * i * 1000;
      total += value;
    }
  }

  if (!found) return -1;
  return sum / total;
}

void findLine() {
  integral = 0;
  if (millis() - lastSeen > LOST_TIME) {
    drive(0, 0);
  } else if (lastError < 0) {
    drive(-TURN_SPEED, TURN_SPEED);
  } else {
    drive(TURN_SPEED, -TURN_SPEED);
  }
}

void drive(int left, int right) {
  setMotor(AIN1, AIN2, PWMA, left * LEFT_TRIM);
  setMotor(BIN1, BIN2, PWMB, right * RIGHT_TRIM);
}

void setMotor(byte in1, byte in2, byte pwm, int speed) {
  speed = constrain(speed, -255, 255);
  digitalWrite(in1, speed > 0 ? HIGH : LOW);
  digitalWrite(in2, speed < 0 ? HIGH : LOW);
  analogWrite(pwm, abs(speed) * MOTOR_MAX / BATTERY);
}

void blinkError() {
  while (true) {
    digitalWrite(LED, HIGH);
    delay(100);
    digitalWrite(LED, LOW);
    delay(100);
  }
}
