#pragma once

#include "core/System.h"
#include "core/events/EventDispatcher.h"
#include "core/shortcuts/SystemShortcuts.h"

#include "ui/Renderer.h"

#include "development/DevelopmentMode.h"

namespace pocketops::core {

class Application {
public:
  Application();

  Application(const Application &) = delete;
  Application &operator=(const Application &) = delete;

  bool begin();

  void update();

  bool isReady() const;

  System &system();

  ui::Renderer &renderer();

private:
  System _system;

  ui::Renderer _renderer;

  shortcuts::SystemShortcuts _systemShortcuts;

  development::DevelopmentMode _developmentMode;

  events::EventDispatcher _dispatcher;

  bool _ready = false;

  void dispatchInputEvents();
};

} // namespace pocketops::core
