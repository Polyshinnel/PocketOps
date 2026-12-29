#include "core/events/EventDispatcher.h"

namespace pocketops::core::events {

bool EventDispatcher::addHandler(EventHandler &handler) {
  if (_dispatching) {
    return false;
  }

  if (_count >= MaxHandlers) {
    return false;
  }

  if (hasHandler(handler)) {
    return false;
  }

  _handlers[_count] = &handler;

  ++_count;

  return true;
}

bool EventDispatcher::removeHandler(EventHandler &handler) {
  if (_dispatching) {
    return false;
  }

  for (std::size_t i = 0; i < _count; ++i) {
    if (_handlers[i] != &handler) {
      continue;
    }

    for (std::size_t j = i; j + 1 < _count; ++j) {
      _handlers[j] = _handlers[j + 1];
    }

    --_count;

    _handlers[_count] = nullptr;

    return true;
  }

  return false;
}

bool EventDispatcher::hasHandler(const EventHandler &handler) const {
  for (std::size_t i = 0; i < _count; ++i) {
    if (_handlers[i] == &handler) {
      return true;
    }
  }

  return false;
}

std::size_t EventDispatcher::count() const { return _count; }

void EventDispatcher::clear() {
  if (_dispatching) {
    return;
  }

  for (std::size_t i = 0; i < _count; ++i) {
    _handlers[i] = nullptr;
  }

  _count = 0;
}

EventResult EventDispatcher::dispatch(const input::KeyEvent &event) {
  if (_dispatching) {
    return EventResult::Ignored;
  }

  _dispatching = true;

  EventResult result = EventResult::Ignored;

  for (std::size_t i = 0; i < _count; ++i) {
    result = _handlers[i]->handleEvent(event);

    if (result == EventResult::Consumed) {
      break;
    }
  }

  _dispatching = false;

  return result;
}

} // namespace pocketops::core::events
