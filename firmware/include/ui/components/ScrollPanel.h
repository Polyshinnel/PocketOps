#pragma once

#include <cstdint>

#include "input/KeyEvent.h"
#include "ui/Renderer.h"
#include "ui/components/Panel.h"
#include "ui/geometry/Overflow.h"

namespace pocketops::ui {

class ScrollPanel {

public:
  void setFocused(bool focused);

  bool isFocused() const;

  bool handleEvent(const input::KeyEvent &event);

  explicit ScrollPanel(const Rect &bounds);

  void setBounds(const Rect &bounds);

  const Rect &bounds() const;

  Rect viewport() const;

  void setPadding(int32_t padding);

  void setBorderVisible(bool visible);

  void setContentHeight(int32_t height);

  int32_t contentHeight() const;

  int32_t maxScrollOffset() const;

  int32_t scrollOffset() const;

  bool canScroll() const;

  bool setScrollOffset(int32_t offset);

  bool scrollBy(int32_t delta);

  bool scrollUp();

  bool scrollDown();

  bool scrollToTop();

  bool scrollToBottom();

  void setScrollStep(int32_t step);

  int32_t scrollStep() const;

  void setOverflow(Overflow overflow);

  Overflow overflow() const;

  bool hasOverflow() const;

  bool isScrollbarVisible() const;

  Rect scrollbarBounds() const;

  void setScrollbarWidth(int32_t width);

  int32_t scrollbarWidth() const;
  void setBackgroundColor(uint16_t color);

  void setBorderColor(uint16_t color);

  void setRadius(int32_t radius);

  void setVisible(bool visible);

  bool isVisible() const;

  void setScrollbarTrackColor(uint16_t color);

  void setScrollbarThumbColor(uint16_t color);

  Rect scrollbarThumbBounds() const;

  template <typename ContentRenderer>
  void render(Renderer &renderer, ContentRenderer &&renderContent) const;

private:
  bool _focused = false;

  Panel _panel;

  int32_t _contentHeight = 0;

  int32_t _scrollOffset = 0;

  int32_t _scrollStep = 16;

  void clampScrollOffset();

  int32_t _scrollbarWidth = 4;

  Overflow _overflow = Overflow::Auto;

  static constexpr int32_t ScrollbarGap = 2;

  Rect innerBounds() const;

  uint16_t _scrollbarTrackColor = theme::Background;

  uint16_t _scrollbarThumbColor = theme::Accent;

  static constexpr int32_t MinThumbHeight = 4;

  void renderScrollbar(Renderer &renderer) const;
};

template <typename ContentRenderer>
void ScrollPanel::render(Renderer &renderer,
                         ContentRenderer &&renderContent) const {
  if (!isVisible() || bounds().isEmpty()) {
    return;
  }

  _panel.render(renderer);

  const Rect area = viewport();

  if (!area.isEmpty()) {

    if (renderer.pushClip(area)) {

      if (renderer.pushTranslation(area.x, area.y - _scrollOffset)) {

        renderContent(renderer);

        renderer.popTranslation();
      }

      renderer.popClip();
    }
  }

  renderScrollbar(renderer);
}

} // namespace pocketops::ui
