#include <StoryBoardLib.h>

StoryBoard storyBoard(1);

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  storyBoard.AddAlternantContinuous(500,
    []() { digitalWrite(LED_BUILTIN, HIGH); },
    []() { digitalWrite(LED_BUILTIN, LOW); });
}

void loop() { storyBoard.Update(); }
