#pragma once

#include "core/events/EventResult.h"
#include "input/KeyEvent.h"

namespace pocketops::core::events {

class EventHandler {
public:
  virtual ~EventHandler() = default;

  virtual EventResult handleEvent(const input::KeyEvent &event) = 0;
};

} // namespace pocketops::core::events
