#include "core/Application.h"

#include <Arduino.h>

namespace pocketops::core {

Application::Application()
    : _renderer(_system.canvas()), _developmentMode(_system, _renderer) {}

bool Application::begin() {
  if (!_system.begin()) {
    return false;
  }

  _developmentMode.begin();

  return true;
}

void Application::update() {
  if (!isReady()) {
    delay(100);
    return;
  }

  _system.update();
  _developmentMode.update();

  delay(1);
}

bool Application::isReady() const { return _system.isReady(); }

System &Application::system() { return _system; }

ui::Renderer &Application::renderer() { return _renderer; }

} // namespace pocketops::core
