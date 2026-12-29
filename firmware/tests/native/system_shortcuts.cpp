#include <cassert>
#include <cstdio>

#include "core/shortcuts/SystemShortcuts.h"

using namespace pocketops;
using namespace pocketops::input;
using namespace pocketops::core::events;
using namespace pocketops::core::shortcuts;

namespace {

uint8_t brightness = 0;

unsigned brightnessCalls = 0;
unsigned sleepCalls = 0;
unsigned wakeupCalls = 0;

} // namespace

// Test implementation of Display HAL

namespace pocketops::hal {

void Display::setBrightness(uint8_t value) {
  ::brightness = value;

  ++brightnessCalls;
}

void Display::sleep() { ++sleepCalls; }

void Display::wakeup() { ++wakeupCalls; }

} // namespace pocketops::hal

int main() {
  hal::Display display;

  SystemShortcuts shortcuts(display);

  KeyEvent event{};

  event.action = hal::KeyAction::Pressed;

  // F1

  event.key = Key::F1;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(brightness == 32);

  std::puts("F1 brightness: PASS");

  // F2

  event.key = Key::F2;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(brightness == 128);

  std::puts("F2 brightness: PASS");

  // F3

  event.key = Key::F3;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(brightness == 255);
  assert(brightnessCalls == 3);

  std::puts("F3 brightness: PASS");

  // F4

  event.key = Key::F4;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(sleepCalls == 1);

  std::puts("Display sleep: PASS");

  // F5

  event.key = Key::F5;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(wakeupCalls == 1);

  std::puts("Display wakeup: PASS");

  // Reserved key release

  event.key = Key::F1;
  event.action = hal::KeyAction::Released;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(brightnessCalls == 3);
  assert(brightness == 255);

  std::puts("Reserved release consumed: PASS");

  // Reserved key repeat

  event.action = hal::KeyAction::Repeat;

  assert(shortcuts.handleEvent(event) == EventResult::Consumed);

  assert(brightnessCalls == 3);

  std::puts("Reserved repeat consumed: PASS");

  // Contextual key

  event.key = Key::F7;
  event.action = hal::KeyAction::Pressed;

  assert(shortcuts.handleEvent(event) == EventResult::Ignored);

  std::puts("Contextual key ignored: PASS");

  // Component key

  event.key = Key::Enter;

  assert(shortcuts.handleEvent(event) == EventResult::Ignored);

  std::puts("Component key ignored: PASS");

  // Escape is not reserved yet

  event.key = Key::Escape;

  assert(shortcuts.handleEvent(event) == EventResult::Ignored);

  std::puts("Escape deferred: PASS");

  assert(brightnessCalls == 3);
  assert(sleepCalls == 1);
  assert(wakeupCalls == 1);

  std::printf("SystemShortcuts size: %zu bytes\n", sizeof(SystemShortcuts));

  std::puts("All shortcut tests: PASS");

  return 0;
}
