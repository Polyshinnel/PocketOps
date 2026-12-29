#include "development/screens/ButtonTestScreen.h"

#include <Arduino.h>

#include "ui/components/Label.h"
#include "ui/theme/Theme.h"

namespace pocketops::development {

using namespace pocketops::ui;

namespace theme = pocketops::ui::theme;

ButtonTestScreen::ButtonTestScreen(ui::Renderer &renderer)
    : _renderer(renderer), _buttons{Button({4, 28, 232, 24}, "Настройки"),
                                    Button({4, 56, 232, 24}, "Диагностика"),
                                    Button({4, 84, 232, 24}, "Недоступно")} {}

void ButtonTestScreen::open() {
  _focusedButton = 0;
  _activations = 0;

  for (auto &button : _buttons) {
    button.setFocused(false);
  }

  _buttons[2].setEnabled(false);
  _buttons[0].setFocused(true);

  _active = true;

  render();

  Serial.printf("Button object size: %u bytes\n",
                static_cast<unsigned>(sizeof(Button)));

  Serial.printf("ButtonTestScreen size: %u bytes\n",
                static_cast<unsigned>(sizeof(ButtonTestScreen)));
}

void ButtonTestScreen::close() {
  for (auto &button : _buttons) {
    button.setFocused(false);
  }

  _active = false;
}

bool ButtonTestScreen::isActive() const { return _active; }

void ButtonTestScreen::moveFocus(int32_t direction) {
  _buttons[_focusedButton].setFocused(false);

  _focusedButton = (_focusedButton + direction + ButtonCount) % ButtonCount;

  _buttons[_focusedButton].setFocused(true);

  render();
}

void ButtonTestScreen::handleEvent(const input::KeyEvent &event) {
  using namespace pocketops::input;
  using pocketops::hal::KeyAction;

  if (!_active) {
    return;
  }

  if (event.action == KeyAction::Pressed || event.action == KeyAction::Repeat) {
    switch (event.key) {
    case Key::Up:
      moveFocus(-1);
      return;

    case Key::Down:
      moveFocus(1);
      return;

    default:
      break;
    }
  }

  auto &button = _buttons[_focusedButton];

  const auto previousState = button.state();

  const bool activated = button.handleEvent(event);

  if (activated) {
    ++_activations;

    Serial.printf("[BUTTON] Activated: %s\n", button.text());
  }

  if (activated || previousState != button.state()) {
    render();
  }
}

void ButtonTestScreen::render() {
  _renderer.beginFrame();

  Label title({0, 0, 240, 24}, "UI-06.4 Button");

  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);
  title.render(_renderer);

  for (const auto &button : _buttons) {
    button.render(_renderer);
  }

  char buffer[32];

  snprintf(buffer, sizeof(buffer), "Activations: %lu",
           static_cast<unsigned long>(_activations));

  Label footer({0, 112, 240, 23}, buffer);

  footer.setTextColor(theme::TextMuted);
  footer.setAlignment(TextAlign::Center);
  footer.render(_renderer);

  _renderer.endFrame();
}

} // namespace pocketops::development
