#include "StoryBoardLib.h"
#include <fstream>
#include <iostream>
#include <vector>
unsigned long now;
unsigned long millis() { return now; }
unsigned long micros() { return now * 1000UL; }
std::vector<unsigned long> events;
void hit() { events.push_back(now); }
int main(int argc, char** argv) {
  if (argc != 2) { std::cerr << "Usage: simulator output.svg\n"; return 1; }
  StoryBoard board(3); board.AddSingle(500, hit); board.AddDelay(1000); board.AddRepetitive(500, hit, 3); for (now=0; now<=3000; ++now) board.Update();
  std::ofstream out(argv[1]);
  if (!out) return 2;
  out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"960\" height=\"300\" viewBox=\"0 0 960 300\" role=\"img\"><title>StoryBoard | queued time</title><rect width=\"960\" height=\"300\" rx=\"20\" fill=\"#101b2d\"/><g font-family=\"sans-serif\" fill=\"#edf4ff\"><text x=\"40\" y=\"55\" font-size=\"30\" font-weight=\"bold\">StoryBoard | queued time</text><text x=\"40\" y=\"90\" font-size=\"17\">Real library trace: one action, a delay, then three repeated actions.</text><path d=\"M60 180H900\" stroke=\"#8496ae\" stroke-width=\"3\"/>";
  for (unsigned i = 0; i <= 4; ++i) out << "<text x=\"" << (60+i*210) << "\" y=\"220\" text-anchor=\"middle\" font-size=\"16\">" << i*3000/4 << " ms</text>";
  for (auto event : events) {
    unsigned x = 60 + static_cast<unsigned>(event*840/3000);
    out << "<circle cx=\"" << x << "\" cy=\"180\" r=\"9\" fill=\"#5ee4bf\"/><text x=\"" << x << "\" y=\"150\" text-anchor=\"middle\" font-size=\"18\">" << event << "</text>";
  }
  out << "<text x=\"40\" y=\"270\" font-size=\"16\" fill=\"#acbed6\">Update() polls without waiting. Each task interval starts when it reaches the queue head.</text></g></svg>\n";
}
