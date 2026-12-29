#include <cassert>
#include <cstdio>
#include <type_traits>

#include "core/events/EventHandler.h"

using namespace pocketops::core::events;
using namespace pocketops::input;

class TestHandler final : public EventHandler {
public:
  EventResult handleEvent(const KeyEvent &event) override {
    if (event.key == Key::Enter) {
      return EventResult::Consumed;
    }

    return EventResult::Ignored;
  }
};

int main() {
  static_assert(std::is_abstract_v<EventHandler>);

  static_assert(std::has_virtual_destructor_v<EventHandler>);

  static_assert(sizeof(EventResult) == 1);

  TestHandler handler;

  EventHandler &base = handler;

  KeyEvent event{};

  event.key = Key::Enter;

  assert(base.handleEvent(event) == EventResult::Consumed);

  event.key = Key::Escape;

  assert(base.handleEvent(event) == EventResult::Ignored);

  std::printf("EventHandler contract: PASS\n");

  return 0;
}
