#pragma once

#include "input/KeyEvent.h"
#include "ui/Renderer.h"
#include "ui/components/ScrollPanel.h"

namespace pocketops::development::screens {

class ScrollPanelTestScreen {
public:
  explicit ScrollPanelTestScreen(ui::Renderer &renderer);

  ScrollPanelTestScreen(const ScrollPanelTestScreen &) = delete;

  ScrollPanelTestScreen &operator=(const ScrollPanelTestScreen &) = delete;

  void open();

  void close();

  bool isActive() const;

  void handleEvent(const input::KeyEvent &event);

private:
  ui::Renderer &_renderer;

  ui::ScrollPanel _panel;

  bool _active = false;

  void render();

  void cycleOverflow();
};

} // namespace pocketops::development::screens
