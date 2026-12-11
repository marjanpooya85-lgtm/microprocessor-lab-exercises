const int X = 0;
const int Y = 1;

const int LED_UP = 3;
const int LED_DOWN = 4;
const int LED_LEFT = 5;
const int LED_RIGHT = 6;

void setup() {
  pinMode(LED_UP, OUTPUT);
  pinMode(LED_DOWN, OUTPUT);
  pinMode(LED_LEFT, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int xValue = analogRead(X);
  int yValue = analogRead(Y);
  
  Serial.print("X value : ");
  Serial.print(xValue);
  Serial.print("\t\t");
  Serial.print("Y value : ");
  Serial.println(yValue);

  if (yValue > 700) {
    digitalWrite(LED_UP, HIGH);
    digitalWrite(LED_DOWN, LOW);
  } else if (yValue < 300) {
    digitalWrite(LED_DOWN, HIGH);
    digitalWrite(LED_UP, LOW);
  } else {
    digitalWrite(LED_UP, LOW);
    digitalWrite(LED_DOWN, LOW);
  }

  if (xValue > 700) {
    digitalWrite(LED_RIGHT, HIGH);
    digitalWrite(LED_LEFT, LOW);
  } else if (xValue < 300) {
    digitalWrite(LED_LEFT, HIGH);
    digitalWrite(LED_RIGHT, LOW);
  } else {
    digitalWrite(LED_RIGHT, LOW);
    digitalWrite(LED_LEFT, LOW);
  }

  delay(100);
}
