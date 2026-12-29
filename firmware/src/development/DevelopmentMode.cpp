#include "development/DevelopmentMode.h"

#include "development/tests/ComponentTests.h"
#include "development/tests/GraphicsTests.h"

#include "diagnostics/InputDiagnostics.h"
#include "diagnostics/MemoryDiagnostics.h"
#include "diagnostics/RenderDiagnostics.h"

namespace pocketops::development {

using namespace pocketops::input;
using pocketops::hal::KeyAction;

namespace memoryDiag = pocketops::diagnostics::memory;
namespace inputDiag = pocketops::diagnostics::input;
namespace rendererDiag = pocketops::diagnostics::renderer;

DevelopmentMode::DevelopmentMode(core::System &system, ui::Renderer &renderer)
    : _system(system), _renderer(renderer), _buttonScreen(renderer),
      _listScreen(renderer), _powerScreen(system.power(), renderer) {}

void DevelopmentMode::begin() {
  closeInteractiveScreens();
  _listScreen.open();

  memoryDiag::print();
}

void DevelopmentMode::update() {
  KeyEvent event{};

  while (_system.input().pollEvent(event)) {
    inputDiag::print(event);

    handleEvent(event);
  }
}

void DevelopmentMode::closeInteractiveScreens() {
  _buttonScreen.close();
  _listScreen.close();
  _powerScreen.close();
}

bool DevelopmentMode::handleGlobalShortcut(const input::KeyEvent &event) {
  if (event.action != KeyAction::Pressed) {
    return false;
  }

  switch (event.key) {
  case Key::F1:
    _system.display().setBrightness(32);
    return true;

  case Key::F2:
    _system.display().setBrightness(128);
    return true;

  case Key::F3:
    _system.display().setBrightness(255);
    return true;

  case Key::F4:
    _system.display().sleep();
    return true;

  case Key::F5:
    _system.display().wakeup();
    return true;

  case Key::F6:
    closeInteractiveScreens();

    components::testProgressBars(_renderer);
    components::testProgressBarLogic();

    memoryDiag::print();
    return true;

  case Key::F7:
    closeInteractiveScreens();

    components::testComponentMemory(_renderer);
    return true;

  case Key::F8:
    components::testButtonLogic();
    components::testListLogic();

    rendererDiag::print(_renderer);
    memoryDiag::print();
    return true;

  case Key::F9:
    closeInteractiveScreens();
    _buttonScreen.open();
    return true;

  case Key::F10:
    closeInteractiveScreens();
    _listScreen.open();
    return true;

  case Key::F11:
    if (_system.isSpeakerAvailable()) {
      _system.speaker().tone(1000, 500);
    }
    return true;

  case Key::F12:
    if (_system.isSpeakerAvailable()) {
      _system.speaker().stop();
    }
    return true;

  default:
    return false;
  }
}

void DevelopmentMode::handleEvent(const input::KeyEvent &event) {
  if (handleGlobalShortcut(event)) {
    return;
  }

  if (event.action == KeyAction::Pressed && event.key == Key::Character &&
      event.modifiers == modifier::None) {
    switch (event.character) {
    case U'1':
      closeInteractiveScreens();
      graphics::testRenderer(_renderer);
      return;
    case U'2':
      closeInteractiveScreens();
      graphics::testLabel(_renderer);
      return;
    default:
      break;
    }
  }

  if (_listScreen.isActive() || _buttonScreen.isActive() ||
      _powerScreen.isActive()) {
    if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
      closeInteractiveScreens();
      components::testComponents(_renderer);
    } else if (_listScreen.isActive()) {
      _listScreen.handleEvent(event);
    } else if (_buttonScreen.isActive()) {
      _buttonScreen.handleEvent(event);
    } else {
      _powerScreen.handleEvent(event);
    }
    return;
  }

  if (event.key == Key::Enter && event.action == KeyAction::Pressed) {
    _powerScreen.open();
  }
}
} // namespace pocketops::development
