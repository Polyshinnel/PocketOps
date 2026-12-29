#include "development/screens/PowerTestScreen.h"

#include <cstdio>

#include "diagnostics/PowerDiagnostics.h"
#include "ui/components/Label.h"
#include "ui/components/Panel.h"
#include "ui/components/ProgressBar.h"
#include "ui/components/Separator.h"
#include "ui/theme/Theme.h"

namespace pocketops::development {

using namespace pocketops::ui;
namespace powerDiag = pocketops::diagnostics::power;
namespace theme = pocketops::ui::theme;

PowerTestScreen::PowerTestScreen(hal::Power &power, ui::Renderer &renderer)
    : _power(power), _renderer(renderer) {}

void PowerTestScreen::open() {
  _active = true;
  render();
}

void PowerTestScreen::close() { _active = false; }

bool PowerTestScreen::isActive() const { return _active; }

void PowerTestScreen::handleEvent(const input::KeyEvent &event) {
  if (_active && event.key == input::Key::Enter &&
      event.action == hal::KeyAction::Pressed) {
    render();
  }
}

void PowerTestScreen::render() {
  const auto snapshot = powerDiag::capture(_power);

  powerDiag::print(snapshot);

  _renderer.beginFrame();

  Label title({0, 0, 240, 22}, "Система питания");

  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);
  title.render(_renderer);

  Separator header({4, 22, 232, 2});
  header.render(_renderer);

  Panel panel({4, 28, 232, 78});
  panel.render(_renderer);

  Label levelTitle({12, 30, 120, 20}, "Заряд");

  levelTitle.setBackgroundColor(theme::Surface);
  levelTitle.render(_renderer);

  char levelBuffer[16];

  if (snapshot.isLevelValid()) {
    snprintf(levelBuffer, sizeof(levelBuffer), "%ld%%",
             static_cast<long>(snapshot.level));
  } else {
    snprintf(levelBuffer, sizeof(levelBuffer), "N/A");
  }

  Label levelValue({136, 30, 92, 20}, levelBuffer);

  levelValue.setAlignment(TextAlign::Right);
  levelValue.setBackgroundColor(theme::Surface);

  levelValue.setTextColor(snapshot.isLevelValid() ? theme::Accent
                                                  : theme::TextMuted);

  levelValue.render(_renderer);

  ProgressBar battery({12, 52, 216, 16});

  battery.setBackgroundColor(theme::Background);

  if (snapshot.isLevelValid()) {
    battery.setValue(snapshot.level);

    if (snapshot.level <= 15) {
      battery.setFillColor(theme::Error);
    } else if (snapshot.level <= 30) {
      battery.setFillColor(theme::Warning);
    }
  }

  battery.render(_renderer);

  Label voltageTitle({12, 76, 126, 24}, "Напряжение");

  voltageTitle.setTextColor(theme::TextMuted);
  voltageTitle.setBackgroundColor(theme::Surface);
  voltageTitle.render(_renderer);

  char voltageBuffer[24];

  if (snapshot.isVoltageValid()) {
    snprintf(voltageBuffer, sizeof(voltageBuffer), "%ld мВ",
             static_cast<long>(snapshot.voltageMv));
  } else {
    snprintf(voltageBuffer, sizeof(voltageBuffer), "N/A");
  }

  Label voltageValue({138, 76, 90, 24}, voltageBuffer);

  voltageValue.setAlignment(TextAlign::Right);
  voltageValue.setBackgroundColor(theme::Surface);
  voltageValue.render(_renderer);

  Separator footerLine({4, 114, 232, 2});
  footerLine.render(_renderer);

  Label footer({0, 116, 240, 19}, "Enter Refresh");

  footer.setTextColor(theme::TextMuted);
  footer.setAlignment(TextAlign::Center);
  footer.render(_renderer);

  _renderer.endFrame();
}

} // namespace pocketops::development
