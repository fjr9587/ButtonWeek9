#include "BetterButton.h"

int notes[4] = { 60, 62, 64, 65 };   // C, D, E, F
int leds[4]  = { 2, 3, 4, 5 };

int button1Pin = 36;
int button2Pin = 37;
int button3Pin = 38;
int button4Pin = 39;
int button5Pin = 31;

int led1 = 12;

BetterButton button1(button1Pin, 0);
BetterButton button2(button2Pin, 1);
BetterButton button3(button3Pin, 2);
BetterButton button4(button4Pin, 3);

BetterButton* buttonArray[4] = { &button1, &button2, &button3, &button4 };

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    buttonArray[i]->pressHandler(onPress);
    buttonArray[i]->releaseHandler(onRelease);
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {
    buttonArray[i]->process();
  }
}

void onPress(int val) {
  usbMIDI.sendNoteOn(notes[val], 127, 1);
  digitalWrite(leds[val], HIGH);
}

void onRelease(int val) {
  usbMIDI.sendNoteOff(notes[val], 0, 1);
  digitalWrite(leds[val], LOW);
}