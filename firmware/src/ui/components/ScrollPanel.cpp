#include "ui/components/ScrollPanel.h"

#include <algorithm>

namespace pocketops::ui {

ScrollPanel::ScrollPanel(const Rect &bounds) : _panel(bounds) {}

void ScrollPanel::setBounds(const Rect &bounds) {
  _panel.setBounds(bounds);

  clampScrollOffset();
}

const Rect &ScrollPanel::bounds() const { return _panel.bounds(); }

Rect ScrollPanel::viewport() const { return _panel.contentBounds(); }

void ScrollPanel::setPadding(int32_t padding) {
  _panel.setPadding(padding);

  clampScrollOffset();
}

void ScrollPanel::setBorderVisible(bool visible) {
  _panel.setBorderVisible(visible);

  clampScrollOffset();
}

void ScrollPanel::setContentHeight(int32_t height) {
  _contentHeight = std::max(int32_t{0}, height);

  clampScrollOffset();
}

int32_t ScrollPanel::contentHeight() const { return _contentHeight; }

int32_t ScrollPanel::maxScrollOffset() const {
  const Rect area = viewport();

  if (area.isEmpty()) {
    return 0;
  }

  return std::max(int32_t{0}, _contentHeight - area.height);
}

int32_t ScrollPanel::scrollOffset() const { return _scrollOffset; }

bool ScrollPanel::canScroll() const { return maxScrollOffset() > 0; }

void ScrollPanel::clampScrollOffset() {
  _scrollOffset = std::clamp(_scrollOffset, int32_t{0}, maxScrollOffset());
}

bool ScrollPanel::setScrollOffset(int32_t offset) {
  const int32_t target = std::clamp(offset, int32_t{0}, maxScrollOffset());

  if (_scrollOffset == target) {
    return false;
  }

  _scrollOffset = target;

  return true;
}

bool ScrollPanel::scrollBy(int32_t delta) {
  const int64_t target = static_cast<int64_t>(_scrollOffset) + delta;

  const int64_t clamped =
      std::clamp(target, int64_t{0}, static_cast<int64_t>(maxScrollOffset()));

  return setScrollOffset(static_cast<int32_t>(clamped));
}

bool ScrollPanel::scrollUp() { return scrollBy(-_scrollStep); }

bool ScrollPanel::scrollDown() { return scrollBy(_scrollStep); }

bool ScrollPanel::scrollToTop() { return setScrollOffset(0); }

bool ScrollPanel::scrollToBottom() {
  return setScrollOffset(maxScrollOffset());
}

void ScrollPanel::setScrollStep(int32_t step) {
  _scrollStep = std::max(int32_t{1}, step);
}

int32_t ScrollPanel::scrollStep() const { return _scrollStep; }

} // namespace pocketops::ui
