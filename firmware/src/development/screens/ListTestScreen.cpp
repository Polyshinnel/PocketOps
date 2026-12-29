#include "development/screens/ListTestScreen.h"

#include <Arduino.h>

#include "ui/components/Label.h"
#include "ui/components/Separator.h"
#include "ui/theme/Theme.h"

namespace pocketops::development {

using namespace pocketops::ui;

namespace theme = pocketops::ui::theme;

ListTestScreen::ListTestScreen(ui::Renderer &renderer)
    : _renderer(renderer),
      _items{ListItem("Серверы", ">"),       ListItem("Контейнеры", ">"),
             ListItem("Развёртывания", ">"), ListItem("Мониторинг", ">"),
             ListItem("Сеть", ">"),          ListItem("Диагностика", ">"),
             ListItem("Файлы", ">"),         ListItem("Терминал", ">"),
             ListItem("Обновления", ">"),    ListItem("Настройки", ">")},
      _list({4, 26, 232, 88}, 22) {}

void ListTestScreen::open() {
  _items[8].setEnabled(false);

  _list.setItems(_items, ItemCount);
  _list.setFocused(true);

  _active = true;

  render();

  Serial.printf("ListItem object size: %u bytes\n",
                static_cast<unsigned>(sizeof(ListItem)));

  Serial.printf("List object size: %u bytes\n",
                static_cast<unsigned>(sizeof(List)));

  Serial.printf("ListTestScreen size: %u bytes\n",
                static_cast<unsigned>(sizeof(ListTestScreen)));
}

void ListTestScreen::close() {
  _list.setFocused(false);

  _active = false;
}

bool ListTestScreen::isActive() const { return _active; }

void ListTestScreen::handleEvent(const input::KeyEvent &event) {
  if (!_active) {
    return;
  }

  const auto result = _list.handleEvent(event);

  switch (result) {
  case ListEvent::SelectionChanged:
    Serial.printf("[LIST] Selected: %ld, offset: %ld\n",
                  static_cast<long>(_list.selectedIndex()),
                  static_cast<long>(_list.scrollOffset()));

    render();
    break;

  case ListEvent::Activated:
    if (const auto *item = _list.selectedItem()) {
      Serial.printf("[LIST] Activated: %s\n", item->text());
    }
    break;

  case ListEvent::None:
    break;
  }
}

void ListTestScreen::render() {
  _renderer.beginFrame();

  Label title({0, 0, 240, 22}, "PocketOps");

  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);
  title.render(_renderer);

  Separator header({4, 22, 232, 2});
  header.render(_renderer);

  _list.render(_renderer);

  Separator footerSeparator({4, 114, 232, 2});
  footerSeparator.render(_renderer);

  Label navigation({4, 116, 164, 19}, "↑↓ Navigate");

  navigation.setTextColor(theme::TextMuted);
  navigation.render(_renderer);

  char buffer[24];

  snprintf(buffer, sizeof(buffer), "%ld/%ld",
           static_cast<long>(_list.selectedIndex() + 1),
           static_cast<long>(_list.count()));

  Label position({172, 116, 64, 19}, buffer);

  position.setTextColor(theme::TextMuted);
  position.setAlignment(TextAlign::Right);
  position.render(_renderer);

  _renderer.endFrame();
}

} // namespace pocketops::development
