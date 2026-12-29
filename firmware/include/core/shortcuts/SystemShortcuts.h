#pragma once

#include "core/events/EventHandler.h"
#include "hal/Display.h"

namespace pocketops::core::shortcuts {

class SystemShortcuts final : public events::EventHandler {
public:
  explicit SystemShortcuts(hal::Display &display);

  events::EventResult handleEvent(const input::KeyEvent &event) override;

private:
  hal::Display &_display;
};

} // namespace pocketops::core::shortcuts
