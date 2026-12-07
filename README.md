# Arduino StoryBoard

Queue timed callbacks and keep your Arduino loop responsive.

![Storyboard — an Arduino library by Luis Llamas](docs/images/cover.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-Storyboard/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-Storyboard/actions/workflows/ci.yml)

StoryBoard stores a fixed-capacity queue of actions. Call `Update()` from `loop()`; the next action runs after its interval without a blocking `delay()`. Use it for LED patterns, staged behavior and sequences that leave time for other work.

- **Six task types:** delay, single, repeated, continuous, alternating and continuous alternating.
- **Fixed capacity:** storage is allocated once per object; adding to a full queue does nothing.
- **Completion callbacks:** chain another sequence when a finite task finishes.
- **Rollover-safe intervals:** elapsed-time arithmetic handles `millis()` wrapping.

## Quick start

Use an Arduino Uno and its built-in LED. No external wiring is needed. This is the complete [Blink example](examples/Blink/Blink.ino):

```cpp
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
```

## How scheduling works

![A real library trace of queued actions and delays](docs/images/timeline.svg)

Only the head of the queue is checked. Its interval begins when it reaches the head. For three one-shot tasks with 200 ms intervals, callbacks run at approximately 200, 400 and 600 ms. Late polling executes an overdue task on the next `Update()` and starts the next interval at that point; the scheduler does not burst through missed ticks.

A repeated task executes once and returns to the **tail** with its remaining count. Other queued tasks therefore run between its repetitions. With no other tasks, it repeats every interval. Alternating tasks swap their two actions each time. A repetition count of `0` means continuous operation. Continuous tasks stay queued and never call their completion callback.

Callbacks run synchronously inside `Update()`. Keep them short. One task is consumed per call, including zero-delay tasks. A callback can enqueue work into the slot just freed. If it fills that slot, an attempted automatic repeat may be dropped because the queue is full.

## API reference

Include `StoryBoardLib.h`. `Action` is `void (*)()` and may be `nullptr`.

| Method | Behavior |
| --- | --- |
| `StoryBoard(size_t capacity)` | Allocate `capacity` task slots; zero capacity is safe |
| `size_t Capacity() const` | Maximum task count |
| `size_t Count() const` | Current queued count |
| `bool IsFull() const` / `bool IsEmpty() const` | Queue status |
| `void AddDelay(int time)` | Wait without an action |
| `void AddSingle(int time, Action action)` | Run once |
| `void AddRepetitive(int time, Action action, unsigned int repetitions)` | Run the requested number of times; zero means continuous |
| `void AddContinuous(int time, Action action)` | Repeat indefinitely |
| `void AddAlternant(int time, Action action, Action alternateAction, unsigned int repetitions)` | Alternate actions for that many total executions |
| `void AddAlternantContinuous(int time, Action action, Action alternateAction)` | Alternate indefinitely |
| `void Update()` | Poll and execute at most one due task |

Every `Add...` overload also accepts a final `Action callback`. For finite tasks, it runs after the final action. For `AddDelay`, it runs at the end of the delay. The add methods return `void`; check `IsFull()` before adding when successful insertion matters.

Times are milliseconds in an `int`. On AVR, this limits positive intervals to 32767 ms. Negative values are treated as zero. Each queued task uses `sizeof(Task)` bytes, with board-dependent pointer sizes, plus the object overhead. Objects own their storage and copying creates an independent queue. Allocate long-lived objects globally and avoid repeated allocation on small boards.

## Examples

| Example | Demonstrates | Hardware |
| --- | --- | --- |
| [StoryBoard](examples/StoryBoard/StoryBoard.ino) | Single action, delay, repetitions | Serial Monitor at 115200 baud |
| [Blink](examples/Blink/Blink.ino) | Continuous alternating actions | Built-in LED |

## Installation

Download this repository as a ZIP and choose **Sketch > Include Library > Add .ZIP Library** in the Arduino IDE. Include the header shown in the quick start.

For PlatformIO, use the repository directly:

```ini
lib_deps = https://github.com/luisllamasbinaburo/Arduino-Storyboard.git
```

## Platforms

| Target | Requirements | Validation |
| --- | --- | --- |
| Arduino Uno / AVR | Arduino core, C++11 | CI compiles every example |
| ESP8266 NodeMCU | ESP8266 Arduino core | CI compiles every example |
| ESP32 | ESP32 Arduino core | CI compiles every example |
| Other Arduino boards | Standard Arduino time functions | Intended portable; verify on your board |

No third-party libraries are required. The Uno built-in LED and Serial Monitor are enough to try the examples. LED polarity can differ across boards. On cores without `LED_BUILTIN` (including generic ESP32), the LED examples use GPIO2 as a configurable fallback. Select a suitable output and attach an LED with a series resistor if your board has no built-in LED there.

## Tests and visualization

Native tests use a deterministic fake clock and compile the actual library sources. They cover timing boundaries, rollover and the regression cases fixed in 1.0.1.

```sh
cmake -S extras/test -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

See [the timeline simulator](tools/simulator/README.md) to regenerate the SVG from library execution. Hardware timing and electrical behavior still require a real board.

## License

[Apache-2.0](LICENSE), by [Luis Llamas](https://www.luisllamas.es/). See [CHANGELOG.md](CHANGELOG.md) for release changes.
