#include <cassert>
#include <cstdio>

#include "core/events/EventDispatcher.h"

using namespace pocketops::core::events;
using namespace pocketops::input;

class TestHandler final : public EventHandler {
public:
  Key acceptedKey = Key::Unknown;

  unsigned calls = 0;

  EventResult handleEvent(const KeyEvent &event) override {
    ++calls;

    if (event.key == acceptedKey) {
      return EventResult::Consumed;
    }

    return EventResult::Ignored;
  }
};

int main() {
  EventDispatcher dispatcher;

  TestHandler first;
  TestHandler second;
  TestHandler third;

  first.acceptedKey = Key::F1;
  second.acceptedKey = Key::Enter;
  third.acceptedKey = Key::Escape;

  KeyEvent event{};

  // Empty dispatcher

  assert(dispatcher.count() == 0);

  assert(dispatcher.dispatch(event) == EventResult::Ignored);

  std::puts("Empty dispatcher: PASS");

  // Registration

  assert(dispatcher.addHandler(first));
  assert(dispatcher.addHandler(second));
  assert(dispatcher.addHandler(third));

  assert(dispatcher.count() == 3);
  assert(dispatcher.hasHandler(second));

  std::puts("Registration: PASS");

  // Duplicate registration

  assert(!dispatcher.addHandler(first));
  assert(dispatcher.count() == 3);

  std::puts("Duplicate rejected: PASS");

  // First handler consumes

  event.key = Key::F1;

  assert(dispatcher.dispatch(event) == EventResult::Consumed);

  assert(first.calls == 1);
  assert(second.calls == 0);
  assert(third.calls == 0);

  std::puts("First handler consumes: PASS");

  // Second handler consumes

  event.key = Key::Enter;

  assert(dispatcher.dispatch(event) == EventResult::Consumed);

  assert(first.calls == 2);
  assert(second.calls == 1);
  assert(third.calls == 0);

  std::puts("Second handler consumes: PASS");

  // Last handler consumes

  event.key = Key::Escape;

  assert(dispatcher.dispatch(event) == EventResult::Consumed);

  assert(first.calls == 3);
  assert(second.calls == 2);
  assert(third.calls == 1);

  std::puts("Last handler consumes: PASS");

  // All handlers ignore

  event.key = Key::Down;

  assert(dispatcher.dispatch(event) == EventResult::Ignored);

  assert(first.calls == 4);
  assert(second.calls == 3);
  assert(third.calls == 2);

  std::puts("All handlers ignore: PASS");

  // Remove handler

  assert(dispatcher.removeHandler(second));
  assert(dispatcher.count() == 2);
  assert(!dispatcher.hasHandler(second));

  std::puts("Remove handler: PASS");

  // Removed handler is not called

  event.key = Key::Enter;

  assert(dispatcher.dispatch(event) == EventResult::Ignored);

  assert(second.calls == 3);

  std::puts("Removed handler skipped: PASS");

  // Remove unknown handler

  assert(!dispatcher.removeHandler(second));

  std::puts("Unknown removal rejected: PASS");

  // Order preserved

  first.acceptedKey = Key::Escape;

  event.key = Key::Escape;

  const auto thirdCalls = third.calls;

  assert(dispatcher.dispatch(event) == EventResult::Consumed);

  assert(third.calls == thirdCalls);

  std::puts("Order preserved: PASS");

  // Clear

  dispatcher.clear();

  assert(dispatcher.count() == 0);
  assert(!dispatcher.hasHandler(first));

  assert(dispatcher.dispatch(event) == EventResult::Ignored);

  std::puts("Clear: PASS");

  // Capacity

  TestHandler handlers[EventDispatcher::MaxHandlers + 1];

  for (std::size_t i = 0; i < EventDispatcher::MaxHandlers; ++i) {
    assert(dispatcher.addHandler(handlers[i]));
  }

  assert(dispatcher.count() == EventDispatcher::MaxHandlers);

  assert(!dispatcher.addHandler(handlers[EventDispatcher::MaxHandlers]));

  std::puts("Capacity limit: PASS");

  // Reuse freed slot

  assert(dispatcher.removeHandler(handlers[0]));

  assert(dispatcher.addHandler(handlers[EventDispatcher::MaxHandlers]));

  assert(dispatcher.count() == EventDispatcher::MaxHandlers);

  std::puts("Reuse freed slot: PASS");

  dispatcher.clear();

  std::printf("EventDispatcher size: %zu bytes\n", sizeof(EventDispatcher));

  std::puts("All dispatcher tests: PASS");

  return 0;
}
