#include <Arduino.h>

#include "core/Application.h"
#include "core/System.h"
#include "development/ButtonTestScreen.h"
#include "development/ComponentTests.h"
#include "development/GraphicsTests.h"
#include "development/ListTestScreen.h"
#include "diagnostics/InputDiagnostics.h"
#include "diagnostics/MemoryDiagnostics.h"
#include "diagnostics/PowerDiagnostics.h"
#include "diagnostics/RenderDiagnostics.h"
#include "hal/Display.h"
#include "hal/Speaker.h"
#include "input/InputManager.h"
#include "ui/Renderer.h"
#include "ui/components/Label.h"
#include "ui/components/Panel.h"
#include "ui/components/ProgressBar.h"
#include "ui/components/Separator.h"
#include "ui/theme/Theme.h"

pocketops::core::Application application;

auto &systemCore = application.system();

auto &display = systemCore.display();
auto &canvas = systemCore.canvas();
auto &power = systemCore.power();
auto &speaker = systemCore.speaker();
auto &input = systemCore.input();

auto &renderer = application.renderer();

namespace theme = pocketops::ui::theme;
namespace memoryDiag = pocketops::diagnostics::memory;
namespace inputDiag = pocketops::diagnostics::input;
namespace powerDiag = pocketops::diagnostics::power;
namespace rendererDiag = pocketops::diagnostics::renderer;
namespace graphicsTests = pocketops::development::graphics;
namespace componentTests = pocketops::development::components;
pocketops::development::ButtonTestScreen buttonTestScreen(renderer);
pocketops::development::ListTestScreen listTestScreen(renderer);

uint8_t focusedButton = 0;
uint32_t buttonActivations = 0;

bool buttonTestActive = false;

void renderPowerInfo() {
  using namespace pocketops::ui;

  const auto snapshot = powerDiag::capture(power);

  powerDiag::print(snapshot);

  renderer.beginFrame();

  Label title({0, 0, 240, 22}, "Система питания");

  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);
  title.render(renderer);

  Separator header({4, 22, 232, 2});
  header.render(renderer);

  Panel panel({4, 28, 232, 78});
  panel.render(renderer);

  Label levelTitle({12, 30, 120, 20}, "Заряд");

  levelTitle.setBackgroundColor(theme::Surface);
  levelTitle.render(renderer);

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

  levelValue.render(renderer);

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

  battery.render(renderer);

  Label voltageTitle({12, 76, 126, 24}, "Напряжение");

  voltageTitle.setTextColor(theme::TextMuted);
  voltageTitle.setBackgroundColor(theme::Surface);
  voltageTitle.render(renderer);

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
  voltageValue.render(renderer);

  Separator footerLine({4, 114, 232, 2});
  footerLine.render(renderer);

  Label footer({0, 116, 240, 19}, "Enter Refresh");

  footer.setTextColor(theme::TextMuted);
  footer.setAlignment(TextAlign::Center);
  footer.render(renderer);

  renderer.endFrame();
}

void setup() {
  if (!application.begin()) {
    return;
  }

  listTestScreen.open();

  memoryDiag::print();
}

void loop() {
  using namespace pocketops::input;
  using pocketops::hal::KeyAction;

  if (!application.isReady()) {
    delay(100);
    return;
  }

  application.update();

  KeyEvent event{};

  while (input.pollEvent(event)) {
    inputDiag::print(event);

    // Global system shortcuts
    if (event.action == KeyAction::Pressed) {
      switch (event.key) {
      case Key::F1:
        display.setBrightness(32);
        continue;

      case Key::F2:
        display.setBrightness(128);
        continue;

      case Key::F3:
        display.setBrightness(255);
        continue;

      case Key::F4:
        display.sleep();
        continue;

      case Key::F5:
        display.wakeup();
        continue;

      case Key::F6:
        buttonTestActive = false;
        listTestScreen.close();

        componentTests::testProgressBars(renderer);
        componentTests::testProgressBarLogic();
        memoryDiag::print();

        continue;

      case Key::F7:
        buttonTestActive = false;
        listTestScreen.close();

        componentTests::testComponentMemory(renderer);
        continue;

      case Key::F8:
        componentTests::testButtonLogic();
        componentTests::testListLogic();
        rendererDiag::print(renderer);
        memoryDiag::print();
        continue;

      case Key::F9:
        listTestScreen.close();
        buttonTestScreen.open();
        continue;

      case Key::F10:
        buttonTestScreen.close();
        listTestScreen.open();
        continue;

      case Key::F11:
        if (systemCore.isSpeakerAvailable()) {
          speaker.tone(1000, 5000);
        }
        continue;

      case Key::F12:
        if (systemCore.isSpeakerAvailable()) {
          speaker.stop();
        }
        continue;

      default:
        break;
      }
    }

    if (event.key == Key::Character && event.action == KeyAction::Pressed &&
        event.modifiers == modifier::None) {
      switch (event.character) {
      case U'1':
        graphicsTests::testRenderer(renderer);
        continue;

      case U'2':
        graphicsTests::testLabel(renderer);
        continue;

      default:
        break;
      }
    }

    if (listTestScreen.isActive()) {
      if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
        listTestScreen.close();

        componentTests::testComponents(renderer);
      } else {
        listTestScreen.handleEvent(event);
      }

      continue;
    }

    // Active screen events
    if (buttonTestScreen.isActive()) {
      if (event.key == Key::Escape && event.action == KeyAction::Pressed) {
        buttonTestScreen.close();
        componentTests::testComponents(renderer);
      } else {
        buttonTestScreen.handleEvent(event);
      }

      continue;
    }
  }

  delay(1);
}
