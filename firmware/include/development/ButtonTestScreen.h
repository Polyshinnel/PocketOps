#pragma once

#include <cstdint>

#include "input/KeyEvent.h"
#include "ui/Renderer.h"
#include "ui/components/Button.h"

namespace pocketops::development {

class ButtonTestScreen {
public:
  explicit ButtonTestScreen(ui::Renderer &renderer);

  ButtonTestScreen(const ButtonTestScreen &) = delete;
  ButtonTestScreen &operator=(const ButtonTestScreen &) = delete;

  void open();
  void close();

  bool isActive() const;

  void handleEvent(const input::KeyEvent &event);

private:
  static constexpr int32_t ButtonCount = 3;

  ui::Renderer &_renderer;

  ui::Button _buttons[ButtonCount];

  int32_t _focusedButton = 0;
  uint32_t _activations = 0;

  bool _active = false;

  void render();
  void moveFocus(int32_t direction);
};

} // namespace pocketops::development
