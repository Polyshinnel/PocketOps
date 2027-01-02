#pragma once

#include <cstdint>

#include "core/events/EventHandler.h"
#include "ui/Renderer.h"

namespace pocketops::frontend {

class Page : public core::events::EventHandler {
public:
  Page() = default;

  ~Page() override = default;

  Page(const Page &) = delete;

  Page &operator=(const Page &) = delete;

  virtual const char *title() const = 0;

  virtual void onEnter();

  virtual void onExit();

  virtual void onPause();

  virtual void onResume();

  virtual void update(uint32_t now);

  core::events::EventResult handleEvent(const input::KeyEvent &event) override;

  virtual void render(ui::Renderer &renderer) = 0;
};

} // namespace pocketops::frontend
