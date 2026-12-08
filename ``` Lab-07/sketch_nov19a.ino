
const int potPin = A0;
const int IN1    = 9;
const int IN2    = 8;
const int ENA    = 10;

void setup() {

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  int potValue = analogRead(potPin);

  int motorSpeed = map(potValue, 0, 1023, 0, 255);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, motorSpeed);


  Serial.print("Pot Value: ");
  Serial.print(potValue);
  Serial.print(" | Motor Speed (PWM): ");
  Serial.println(motorSpeed);

  delay(50);
}
