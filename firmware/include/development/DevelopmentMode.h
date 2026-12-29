#pragma once

#include "core/System.h"
#include "input/KeyEvent.h"
#include "ui/Renderer.h"

#include "development/screens/ButtonTestScreen.h"
#include "development/screens/ListTestScreen.h"
#include "development/screens/PowerTestScreen.h"

namespace pocketops::development {

class DevelopmentMode {
public:
  DevelopmentMode(core::System &system, ui::Renderer &renderer);

  DevelopmentMode(const DevelopmentMode &) = delete;
  DevelopmentMode &operator=(const DevelopmentMode &) = delete;

  void begin();
  void update();

private:
  core::System &_system;
  ui::Renderer &_renderer;

  ButtonTestScreen _buttonScreen;
  ListTestScreen _listScreen;
  PowerTestScreen _powerScreen;

  void handleEvent(const input::KeyEvent &event);

  bool handleGlobalShortcut(const input::KeyEvent &event);

  void closeInteractiveScreens();
};

} // namespace pocketops::development
