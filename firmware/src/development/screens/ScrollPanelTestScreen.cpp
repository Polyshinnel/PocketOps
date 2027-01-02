#include "development/screens/ScrollPanelTestScreen.h"

#include "ui/components/Button.h"
#include "ui/components/Label.h"
#include "ui/components/ProgressBar.h"
#include "ui/components/Separator.h"

#include <Arduino.h>
#include <cstdio>

namespace pocketops::development::screens {

ScrollPanelTestScreen::ScrollPanelTestScreen(ui::Renderer &renderer)
    : _renderer(renderer), _panel({4, 24, 232, 88}) {
  _panel.setContentHeight(224);
  _panel.setScrollStep(16);
}

void ScrollPanelTestScreen::open() {
  _panel.setOverflow(ui::Overflow::Auto);
  _panel.scrollToTop();
  _panel.setFocused(true);

  _active = true;

  render();

  Serial.printf("ScrollPanelTestScreen size: %zu bytes\n",
                sizeof(ScrollPanelTestScreen));
}

void ScrollPanelTestScreen::close() {
  _panel.setFocused(false);

  _active = false;
}

bool ScrollPanelTestScreen::isActive() const { return _active; }

void ScrollPanelTestScreen::cycleOverflow() {
  using ui::Overflow;

  switch (_panel.overflow()) {
  case Overflow::Auto:
    _panel.setOverflow(Overflow::Scroll);
    break;

  case Overflow::Scroll:
    _panel.setOverflow(Overflow::Hidden);
    break;

  case Overflow::Hidden:
    _panel.setOverflow(Overflow::Auto);
    break;
  }
}

void ScrollPanelTestScreen::handleEvent(const input::KeyEvent &event) {
  if (!_active) {
    return;
  }

  if (_panel.handleEvent(event)) {
    render();

    return;
  }

  if (event.action != hal::KeyAction::Pressed ||
      event.key != input::Key::Character ||
      event.modifiers != input::modifier::None) {
    return;
  }

  switch (event.character) {
  case U'o':
    cycleOverflow();
    render();
    break;

  case U't':
    if (_panel.scrollToTop()) {
      render();
    }
    break;

  case U'b':
    if (_panel.scrollToBottom()) {
      render();
    }
    break;

  default:
    break;
  }
}

void ScrollPanelTestScreen::render() {
  using namespace ui;

  _renderer.beginFrame();

  const char *mode = "Auto";

  switch (_panel.overflow()) {
  case Overflow::Hidden:
    mode = "Hidden";
    break;

  case Overflow::Auto:
    mode = "Auto";
    break;

  case Overflow::Scroll:
    mode = "Scroll";
    break;
  }

  char header[32];

  snprintf(header, sizeof(header), "ScrollPanel: %s", mode);

  _renderer.drawText({0, 0, 240, 22}, header, theme::Accent, theme::Background,
                     TextAlign::Center);

  const int32_t width = _panel.viewport().width;

  Label title({0, 0, width, 22}, "System settings");

  title.setBackgroundColor(theme::Surface);

  Label brightness({0, 28, width, 22}, "Brightness");

  brightness.setBackgroundColor(theme::Surface);

  ProgressBar progress({0, 54, width, 12});

  progress.setValue(75);

  Separator separator({0, 74, width, 2});

  Button network({0, 84, width, 26}, "Network");

  Button diagnostics({0, 118, width, 26}, "Diagnostics");

  Button power({0, 152, width, 26}, "Power");

  Button about({0, 190, width, 26}, "About PocketOps");

  _panel.render(_renderer, [&](Renderer &r) {
    title.render(r);
    brightness.render(r);
    progress.render(r);
    separator.render(r);
    network.render(r);
    diagnostics.render(r);
    power.render(r);
    about.render(r);
  });

  char footer[32];

  snprintf(footer, sizeof(footer), "O:Mode %ld/%ld",
           static_cast<long>(_panel.scrollOffset()),
           static_cast<long>(_panel.maxScrollOffset()));

  _renderer.drawText({0, 116, 240, 19}, footer, theme::TextMuted,
                     theme::Background, TextAlign::Center);

  _renderer.endFrame();
}
} // namespace pocketops::development::screens
