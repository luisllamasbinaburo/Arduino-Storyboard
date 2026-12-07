#include <StoryBoardLib.h>

#ifdef LED_BUILTIN
const int ledPin = LED_BUILTIN;
#else
const int ledPin = 2; // Generic ESP32: choose a suitable output for your board.
#endif

StoryBoard storyBoard(1);

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  storyBoard.AddAlternantContinuous(500,
    []() { digitalWrite(ledPin, HIGH); },
    []() { digitalWrite(ledPin, LOW); });
}

void loop() { storyBoard.Update(); }
