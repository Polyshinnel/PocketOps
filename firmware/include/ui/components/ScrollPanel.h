#pragma once

#include <cstdint>

#include "ui/components/Panel.h"

namespace pocketops::ui {

class ScrollPanel {
public:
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

private:
  Panel _panel;

  int32_t _contentHeight = 0;

  int32_t _scrollOffset = 0;

  int32_t _scrollStep = 16;

  void clampScrollOffset();
};

} // namespace pocketops::ui
