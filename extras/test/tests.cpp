#include "StoryBoardLib.h"
#include <climits>
#include <cstdlib>
#include <iostream>
unsigned long now;
unsigned long millis() { return now; }
unsigned long micros() { return now * 1000UL; }
int hits, completed, alternate;
void hit() { ++hits; }
void done() { ++completed; }
void other() { ++alternate; }
#define CHECK(x) do { if (!(x)) { std::cerr << "Line " << __LINE__ << ": " #x "\n"; return EXIT_FAILURE; } } while(0)
StoryBoard* active;
void enqueue() { active->AddSingle(5, other); }
int main() {
  StoryBoard empty(0); empty.AddSingle(0, hit); empty.Update(); CHECK(empty.IsEmpty() && empty.IsFull());
  now = 1000;
  StoryBoard queue(2); queue.AddSingle(10, hit, done); queue.AddSingle(20, other);
  queue.AddSingle(0, hit); CHECK(queue.Count() == 2);
  now = 1009; queue.Update(); CHECK(hits == 0);
  now = 1013; queue.Update(); CHECK(hits == 1 && completed == 1);
  now = 1032; queue.Update(); CHECK(alternate == 0);
  now = 1034; queue.Update(); CHECK(alternate == 1 && queue.IsEmpty());
  now = ULONG_MAX - 4; queue.AddSingle(10, hit);
  now = 4; queue.Update(); CHECK(hits == 1);
  now = 5; queue.Update(); CHECK(hits == 2);
  StoryBoard repeat(1); now = 0; repeat.AddRepetitive(2, hit, 3, done);
  for (now = 1; now <= 6; ++now) repeat.Update();
  CHECK(hits == 5 && completed == 2 && repeat.IsEmpty());
  repeat.AddAlternant(1, hit, other, 4, done);
  for (int i = 0; i < 4; ++i) { ++now; repeat.Update(); }
  CHECK(hits == 7 && alternate == 3 && completed == 3);
  repeat.AddContinuous(1, hit, done);
  for (int i = 0; i < 3; ++i) { ++now; repeat.Update(); }
  CHECK(completed == 3 && repeat.Count() == 1);
  StoryBoard reentrant(1); active = &reentrant; reentrant.AddSingle(0, enqueue);
  reentrant.Update(); CHECK(reentrant.Count() == 1);
  now += 5; reentrant.Update(); CHECK(alternate == 4 && reentrant.IsEmpty());
  StoryBoard copied(repeat); StoryBoard assigned(0); assigned = repeat;
  ++now; copied.Update(); CHECK(repeat.Count() == 1 && copied.Count() == 1);
  assigned = assigned; assigned.Update(); CHECK(assigned.Count() == 1);
  StoryBoard negative(1); negative.AddSingle(-1, hit); negative.Update(); CHECK(negative.IsEmpty());
  std::cout << "All StoryBoard regression checks passed\n";
}
