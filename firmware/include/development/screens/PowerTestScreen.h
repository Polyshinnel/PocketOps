#pragma once

#include "hal/Power.h"
#include "input/KeyEvent.h"
#include "ui/Renderer.h"

namespace pocketops::development {

class PowerTestScreen {
public:
  PowerTestScreen(hal::Power &power, ui::Renderer &renderer);

  PowerTestScreen(const PowerTestScreen &) = delete;
  PowerTestScreen &operator=(const PowerTestScreen &) = delete;

  void open();
  void close();
  bool isActive() const;
  void handleEvent(const input::KeyEvent &event);

private:
  hal::Power &_power;
  ui::Renderer &_renderer;
  bool _active = false;

  void render();
};

} // namespace pocketops::development
