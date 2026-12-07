#include <StoryBoardLib.h>

StoryBoard storyBoard(4);

void setup() {
  Serial.begin(115200);
  storyBoard.AddSingle(500, []() { Serial.println("First action"); });
  storyBoard.AddDelay(1000);
  storyBoard.AddRepetitive(250, []() { Serial.println("Repeated action"); }, 3);
}

void loop() {
  storyBoard.Update(); // Keep polling; other loop work can run here.
}
