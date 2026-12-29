#include "core/Application.h"

#include <Arduino.h>

#include "diagnostics/InputDiagnostics.h"

namespace pocketops::core {

namespace inputDiag = pocketops::diagnostics::input;

Application::Application()
    : _renderer(_system.canvas()), _systemShortcuts(_system.display()),
      _developmentMode(_system, _renderer) {}

bool Application::begin() {
  if (_ready) {
    return true;
  }

  if (!_system.begin()) {
    return false;
  }

  _dispatcher.clear();

  if (!_dispatcher.addHandler(_systemShortcuts)) {
    Serial.println("[Application] SystemShortcuts registration failed");

    return false;
  }

  if (!_dispatcher.addHandler(_developmentMode)) {
    Serial.println("[Application] DevelopmentMode registration failed");

    _dispatcher.clear();

    return false;
  }

  _developmentMode.begin();

  _ready = true;

  Serial.printf("[Application] Event handlers: %zu\n", _dispatcher.count());

  Serial.printf("[Application] EventDispatcher size: %zu bytes\n",
                sizeof(events::EventDispatcher));

  Serial.printf("[Application] SystemShortcuts size: %zu bytes\n",
                sizeof(shortcuts::SystemShortcuts));

  Serial.printf("[Application] Application size: %zu bytes\n",
                sizeof(Application));

  return true;
}

void Application::update() {
  if (!isReady()) {
    delay(100);

    return;
  }

  _system.update();

  dispatchInputEvents();

  delay(1);
}

void Application::dispatchInputEvents() {
  input::KeyEvent event{};

  while (_system.input().pollEvent(event)) {
    inputDiag::print(event);

    _dispatcher.dispatch(event);
  }
}

bool Application::isReady() const { return _ready && _system.isReady(); }

System &Application::system() { return _system; }

ui::Renderer &Application::renderer() { return _renderer; }

} // namespace pocketops::core
