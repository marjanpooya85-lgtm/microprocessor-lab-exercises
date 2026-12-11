const int joyXPin = A0;
const int joyYPin = A1;
const int motorEN = 9;
const int motorIN1 = 8;
const int motorIN2 = 7;

void setup() {
  pinMode(motorEN, OUTPUT);
  pinMode(motorIN1, OUTPUT);
  pinMode(motorIN2, OUTPUT);
}

void loop() {
  int xValue = analogRead(joyXPin);
  int yValue = analogRead(joyYPin);
  int deadzone = 100;

  if (yValue < (512 - deadzone)) {
    moveMotor(true, 255);
  }
  else if (yValue > (512 + deadzone)) {
    moveMotor(false, 255);
  }
  else if (xValue < (512 - deadzone)) {
    int speed = map(xValue, 512, 0, 0, 255);
    speed = constrain(speed, 0, 255);
    moveMotor(false, speed);
    delay(30);
  }
  else if (xValue > (512 + deadzone)) {
    int speed = map(xValue, 512, 1023, 0, 255);
    speed = constrain(speed, 0, 255);
    moveMotor(true, speed);
    delay(30);
  }
  else {
    stopMotor();
  }
}

void moveMotor(bool forward, int speed) {
  digitalWrite(motorIN1, forward ? HIGH : LOW);
  digitalWrite(motorIN2, forward ? LOW : HIGH);
  analogWrite(motorEN, speed);
}

void stopMotor() {
  digitalWrite(motorIN1, LOW);
  digitalWrite(motorIN2, LOW);
  analogWrite(motorEN, 0);
}
