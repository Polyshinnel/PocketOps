#pragma once

#include "core/System.h"
#include "core/events/EventHandler.h"
#include "ui/Renderer.h"

#include "development/screens/ButtonTestScreen.h"
#include "development/screens/ListTestScreen.h"
#include "development/screens/PowerTestScreen.h"

namespace pocketops::development {

class DevelopmentMode final : public core::events::EventHandler {
public:
  DevelopmentMode(core::System &system, ui::Renderer &renderer);

  DevelopmentMode(const DevelopmentMode &) = delete;
  DevelopmentMode &operator=(const DevelopmentMode &) = delete;

  void begin();

  void update();

  core::events::EventResult handleEvent(const input::KeyEvent &event) override;

private:
  core::System &_system;
  ui::Renderer &_renderer;

  ButtonTestScreen _buttonScreen;
  ListTestScreen _listScreen;
  PowerTestScreen _powerScreen;

  bool handleDevelopmentShortcut(const input::KeyEvent &event);

  void closeInteractiveScreens();
};

} // namespace pocketops::development
