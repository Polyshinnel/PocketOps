#include "core/shortcuts/SystemShortcuts.h"

namespace pocketops::core::shortcuts {

using events::EventResult;
using hal::KeyAction;
using input::Key;

SystemShortcuts::SystemShortcuts(hal::Display &display) : _display(display) {}

EventResult SystemShortcuts::handleEvent(const input::KeyEvent &event) {
  switch (event.key) {
  case Key::F1:
  case Key::F2:
  case Key::F3:
  case Key::F4:
  case Key::F5:
    break;

  default:
    return EventResult::Ignored;
  }

  if (event.action == KeyAction::Pressed) {
    switch (event.key) {
    case Key::F1:
      _display.setBrightness(32);
      break;

    case Key::F2:
      _display.setBrightness(128);
      break;

    case Key::F3:
      _display.setBrightness(255);
      break;

    case Key::F4:
      _display.sleep();
      break;

    case Key::F5:
      _display.wakeup();
      break;

    default:
      break;
    }
  }

  return EventResult::Consumed;
}

} // namespace pocketops::core::shortcuts
