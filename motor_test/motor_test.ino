// Jayam Srivastava

const byte BIN1 = 4;
const byte BIN2 = 5;
const byte STBY = 6;
const byte AIN1 = 7;
const byte AIN2 = 8;
const byte PWMA = 9;
const byte PWMB = 10;

const float BATTERY = 8.4;
const float MOTOR_MAX = 6.0;

// lower the faster side until it goes straight
const float LEFT_TRIM = 1.0;
const float RIGHT_TRIM = 1.0;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);
  delay(3000);

  run(100, 0, 1000);
  run(0, 100, 1000);
  run(-100, -100, 1000);
}

void loop() {
  run(120, 120, 2000);
  delay(3000);
}

void run(int left, int right, unsigned long ms) {
  setMotor(AIN1, AIN2, PWMA, left * LEFT_TRIM);
  setMotor(BIN1, BIN2, PWMB, right * RIGHT_TRIM);
  delay(ms);
  setMotor(AIN1, AIN2, PWMA, 0);
  setMotor(BIN1, BIN2, PWMB, 0);
  delay(1000);
}

void setMotor(byte in1, byte in2, byte pwm, int speed) {
  speed = constrain(speed, -255, 255);
  digitalWrite(in1, speed > 0 ? HIGH : LOW);
  digitalWrite(in2, speed < 0 ? HIGH : LOW);
  analogWrite(pwm, abs(speed) * MOTOR_MAX / BATTERY);
}
