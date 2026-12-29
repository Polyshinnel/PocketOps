#pragma once

#include <cstddef>

#include "core/events/EventHandler.h"
#include "core/events/EventResult.h"

namespace pocketops::core::events {

class EventDispatcher {
public:
  static constexpr std::size_t MaxHandlers = 8;

  EventDispatcher() = default;

  EventDispatcher(const EventDispatcher &) = delete;
  EventDispatcher &operator=(const EventDispatcher &) = delete;

  bool addHandler(EventHandler &handler);
  bool removeHandler(EventHandler &handler);

  bool hasHandler(const EventHandler &handler) const;

  std::size_t count() const;

  void clear();

  EventResult dispatch(const input::KeyEvent &event);

private:
  EventHandler *_handlers[MaxHandlers]{};

  std::size_t _count = 0;

  bool _dispatching = false;
};

} // namespace pocketops::core::events
