#include <Keypad.h>
#include <math.h>

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'F1'},
  {'4', '5', '6', 'F2'},
  {'7', '8', '9', 'F3'},
  {'0', '.', '=', 'F4'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad kpd = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

float num1 = 0;
float num2 = 0;
char op = 0;
bool isDecimal = false;
float decimalMultiplier = 0.1;
int step = 0; 

void setup() {
  Serial.begin(9600);
  Serial.println("Calculator Ready");
}

void loop() {
  char key = kpd.getKey();
  if (!key) return;

  if (key == '.') {
    if (step == 0 || step == 1 || step == 2 || step == 3) {
      if (!isDecimal) {
        isDecimal = true;
        Serial.print(".");
      }
    }
    return;
  }

  if (key == '=') {
    if (step == 1) {
      Serial.print(" = ");
      float result = sqrt(num1);
      Serial.println(result, 4);
      step = 0; num1 = 0; op = 0; isDecimal = false; decimalMultiplier = 0.1;
    } else if (step == 3) {
      float result = 0;
      Serial.print(" = ");
      
      if (op == 'F1') result = num1 + num2;
      if (op == 'F2') result = num1 - num2;
      if (op == 'F3') result = num1 * num2;
      if (op == 'F4') { 
        if (num2 == 0) { Serial.println("Error: Div by 0"); return; }
        result = num1 / num2; 
      }
      
      Serial.println(result, 4);
      step = 0; num1 = 0; num2 = 0; op = 0; isDecimal = false; decimalMultiplier = 0.1;
    } else {
      Serial.println(" Error");
    }
    return;
  }

  if (key == 'F1' || key == 'F2' || key == 'F3' || key == 'F4') {
    if (step == 1) { 
      op = key;
      step = 2; 
      isDecimal = false; 
      decimalMultiplier = 0.1;
      if (key == 'F1') Serial.print("+");
      if (key == 'F2') Serial.print("-");
      if (key == 'F3') Serial.print("*");
      if (key == 'F4') Serial.print("/");
    }
    return;
  }

  if (key >= '0' && key <= '9') {
    if (key == '0' && step == 0) {
      num1 = 0; num2 = 0; op = 0; step = 0; isDecimal = false; decimalMultiplier = 0.1;
      Serial.println("\nCleared");
      return;
    }
    
    if (step == 2) step = 3;
    
    if (step == 0 || step == 1) {
      Serial.print(key);
      if (isDecimal) {
        num1 = num1 + (key - '0') * decimalMultiplier;
        decimalMultiplier /= 10;
      } else {
        num1 = num1 * 10 + (key - '0');
      }
      if (step == 0) step = 1; 
    } else if (step == 3) {
      Serial.print(key);
      if (isDecimal) {
        num2 = num2 + (key - '0') * decimalMultiplier;
        decimalMultiplier /= 10;
      } else {
        num2 = num2 * 10 + (key - '0');
      }
    }
  }
}
