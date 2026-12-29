#pragma once

#include <cstdint>

#include "input/KeyEvent.h"
#include "ui/Renderer.h"
#include "ui/components/List.h"
#include "ui/components/ListItem.h"

namespace pocketops::development {

class ListTestScreen {
public:
  explicit ListTestScreen(ui::Renderer &renderer);

  ListTestScreen(const ListTestScreen &) = delete;
  ListTestScreen &operator=(const ListTestScreen &) = delete;

  void open();
  void close();

  bool isActive() const;

  void handleEvent(const input::KeyEvent &event);

private:
  static constexpr int32_t ItemCount = 10;

  ui::Renderer &_renderer;

  ui::ListItem _items[ItemCount];
  ui::List _list;

  bool _active = false;

  void render();
};

} // namespace pocketops::development
