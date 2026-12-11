int pin = 2;
volatile int state = LOW;

void setup() {
  pinMode(13, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(pin), blink, RISING);
}

void loop() {
  digitalWrite(13, state);
}

void blink() {
  //ISR function
  state = !state;
}
