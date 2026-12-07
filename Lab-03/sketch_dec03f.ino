#include <MaxMatrix.h>

int DIN = 11;
int CLK = 13;
int CS  = 10;
int maxInUse = 2;

MaxMatrix m(DIN, CS, CLK, maxInUse);

byte heart[] = {8, 8,
                0x00,
                0x66,
                0xff,
                0xff,
                0xff,
                0x7e,
                0x3c,
                0x18
               };

//byte heart[8] = {
//  0b00000000,
//  0b01100110,
//  0b11111111,
//  0b11111111,
//  0b11111111,
//  0b01111110,
//  0b00111100,
//  0b00011000
//};

void setup() {
  m.init();
  m.setIntensity(8);
}

void loop() {
  m.writeSprite(0, 0, heart);
  delay(300);
  for (int i = 0; i < 8; i++) {
    m.shiftRight(true, true);
    delay(300);
  }
  m.clear();
}
