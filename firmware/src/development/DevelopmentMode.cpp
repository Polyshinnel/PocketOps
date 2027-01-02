#include "development/DevelopmentMode.h"
#include "development/tests/ComponentTests.h"
#include "development/tests/GraphicsTests.h"

#include "diagnostics/MemoryDiagnostics.h"
#include "diagnostics/RenderDiagnostics.h"

namespace pocketops::development {

using namespace pocketops::input;
using core::events::EventResult;
using hal::KeyAction;
using input::Key;

namespace memoryDiag = pocketops::diagnostics::memory;
namespace rendererDiag = pocketops::diagnostics::renderer;
namespace componentTests = pocketops::development::components;
namespace graphicsTests = pocketops::development::graphics;

DevelopmentMode::DevelopmentMode(core::System &system, ui::Renderer &renderer)
    : _system(system), _renderer(renderer), _buttonScreen(renderer),
      _listScreen(renderer), _powerScreen(system.power(), renderer),
      _scrollPanelScreen(renderer) {}

void DevelopmentMode::begin() {
  closeInteractiveScreens();
  _listScreen.open();

  memoryDiag::print();
}

void DevelopmentMode::closeInteractiveScreens() {
  _buttonScreen.close();
  _listScreen.close();
  _powerScreen.close();
  _scrollPanelScreen.close();
}

bool DevelopmentMode::handleDevelopmentShortcut(const input::KeyEvent &event) {
  switch (event.key) {
  case Key::F6:
  case Key::F7:
  case Key::F8:
  case Key::F9:
  case Key::F10:
  case Key::F11:
  case Key::F12:
    break;

  default:
    return false;
  }

  if (event.action != KeyAction::Pressed) {
    return true;
  }

  switch (event.key) {
  case Key::F6:
    closeInteractiveScreens();

    componentTests::testProgressBars(_renderer);
    componentTests::testProgressBarLogic();

    memoryDiag::print();

    break;

  case Key::F7:
    closeInteractiveScreens();

    componentTests::testComponentMemory(_renderer);

    break;

  case Key::F8:
    componentTests::testButtonLogic();
    componentTests::testListLogic();

    rendererDiag::print(_renderer);
    memoryDiag::print();

    break;

  case Key::F9:
    closeInteractiveScreens();

    _buttonScreen.open();

    break;

  case Key::F10:
    closeInteractiveScreens();

    _listScreen.open();

    break;

  case Key::F11:
    if (_system.isSpeakerAvailable()) {
      _system.speaker().tone(1000, 500);
    }

    break;

  case Key::F12:
    if (_system.isSpeakerAvailable()) {
      _system.speaker().stop();
    }

    break;

  default:
    break;
  }

  return true;
}

EventResult DevelopmentMode::handleEvent(const input::KeyEvent &event) {
  if (handleDevelopmentShortcut(event)) {
    return EventResult::Consumed;
  }

  if (_listScreen.isActive()) {
    if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
      _listScreen.close();

      componentTests::testComponents(_renderer);
    } else {
      _listScreen.handleEvent(event);
    }

    return EventResult::Consumed;
  }

  if (_buttonScreen.isActive()) {
    if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
      _buttonScreen.close();

      componentTests::testComponents(_renderer);
    } else {
      _buttonScreen.handleEvent(event);
    }

    return EventResult::Consumed;
  }

  if (_powerScreen.isActive()) {
    if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
      _powerScreen.close();
      componentTests::testComponents(_renderer);
    } else {
      _powerScreen.handleEvent(event);
    }

    return EventResult::Consumed;
  }

  if (_scrollPanelScreen.isActive()) {
    if (event.key == input::Key::Escape &&
        event.action == hal::KeyAction::Pressed) {
      _scrollPanelScreen.close();

      componentTests::testComponents(_renderer);
    } else {
      _scrollPanelScreen.handleEvent(event);
    }

    return EventResult::Consumed;
  }

  if (event.key == Key::Character && event.modifiers == input::modifier::None) {
    switch (event.character) {
    case U'1':
      if (event.action == KeyAction::Pressed) {
        graphicsTests::testRenderer(_renderer);
      }

      return EventResult::Consumed;

    case U'2':
      if (event.action == KeyAction::Pressed) {
        graphicsTests::testLabel(_renderer);
      }

      return EventResult::Consumed;

    case U'3':
      if (event.action == KeyAction::Pressed) {
        graphicsTests::testClippingLogic(_renderer);
        graphicsTests::testClipping(_renderer);
      }

      return EventResult::Consumed;

    case U'4':
      if (event.action == KeyAction::Pressed) {
        graphicsTests::testTranslationLogic(_renderer);
        graphicsTests::testTranslation(_renderer);
      }

      return EventResult::Consumed;

    case U'5':
      if (event.action == KeyAction::Pressed) {
        componentTests::testScrollPanelLogic();
        componentTests::testScrollPanelOverflow();
        componentTests::testScrollPanelScrollbar();
        componentTests::testScrollPanelRenderState(_renderer);
        componentTests::testScrollPanelRendering(_renderer);
      }

      return EventResult::Consumed;

    case U'6':
      if (event.action == hal::KeyAction::Pressed) {
        closeInteractiveScreens();

        _scrollPanelScreen.open();
      }

      return EventResult::Consumed;

    default:
      break;
    }
  }

  if (event.key == Key::Enter) {
    if (event.action == KeyAction::Pressed) {
      _powerScreen.open();
    }

    return EventResult::Consumed;
  }

  return EventResult::Ignored;
}
} // namespace pocketops::development
