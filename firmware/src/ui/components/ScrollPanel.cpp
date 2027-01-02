#include "ui/components/ScrollPanel.h"

#include <algorithm>

namespace pocketops::ui {

ScrollPanel::ScrollPanel(const Rect &bounds) : _panel(bounds) {}

void ScrollPanel::setBounds(const Rect &bounds) {
  _panel.setBounds(bounds);

  clampScrollOffset();
}

const Rect &ScrollPanel::bounds() const { return _panel.bounds(); }

Rect ScrollPanel::viewport() const {
  Rect area = innerBounds();

  if (isScrollbarVisible()) {
    area.width -= _scrollbarWidth + ScrollbarGap;
  }

  return area;
}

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
  if (_overflow == Overflow::Hidden) {
    return 0;
  }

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

void ScrollPanel::setOverflow(Overflow overflow) {
  _overflow = overflow;

  clampScrollOffset();
}

Overflow ScrollPanel::overflow() const { return _overflow; }

Rect ScrollPanel::innerBounds() const { return _panel.contentBounds(); }

bool ScrollPanel::hasOverflow() const {
  const Rect area = innerBounds();

  return !area.isEmpty() && _contentHeight > area.height;
}

bool ScrollPanel::isScrollbarVisible() const {
  const Rect area = innerBounds();

  if (area.isEmpty()) {
    return false;
  }

  if (area.width <= _scrollbarWidth + ScrollbarGap) {
    return false;
  }

  switch (_overflow) {
  case Overflow::Hidden:
    return false;

  case Overflow::Auto:
    return hasOverflow();

  case Overflow::Scroll:
    return true;
  }

  return false;
}

Rect ScrollPanel::scrollbarBounds() const {
  if (!isScrollbarVisible()) {
    return {};
  }

  const Rect area = innerBounds();

  return {area.right() - _scrollbarWidth, area.y, _scrollbarWidth, area.height};
}

void ScrollPanel::setScrollbarWidth(int32_t width) {
  _scrollbarWidth = std::clamp(width, int32_t{1}, int32_t{16});

  clampScrollOffset();
}

int32_t ScrollPanel::scrollbarWidth() const { return _scrollbarWidth; }

void ScrollPanel::setBackgroundColor(uint16_t color) {
  _panel.setBackgroundColor(color);
}

void ScrollPanel::setBorderColor(uint16_t color) {
  _panel.setBorderColor(color);
}

void ScrollPanel::setRadius(int32_t radius) { _panel.setRadius(radius); }

void ScrollPanel::setVisible(bool visible) { _panel.setVisible(visible); }

bool ScrollPanel::isVisible() const { return _panel.isVisible(); }

void ScrollPanel::setScrollbarTrackColor(uint16_t color) {
  _scrollbarTrackColor = color;
}

void ScrollPanel::setScrollbarThumbColor(uint16_t color) {
  _scrollbarThumbColor = color;
}

Rect ScrollPanel::scrollbarThumbBounds() const {
  const Rect track = scrollbarBounds();

  if (track.isEmpty()) {
    return {};
  }

  const int32_t maximum = maxScrollOffset();

  if (maximum == 0) {
    return track;
  }

  const int32_t viewportHeight = viewport().height;

  const int64_t proportionalHeight =
      static_cast<int64_t>(track.height) * viewportHeight / _contentHeight;

  const int32_t minimumHeight = std::min(MinThumbHeight, track.height);

  const int32_t thumbHeight = std::clamp(
      static_cast<int32_t>(proportionalHeight), minimumHeight, track.height);

  const int32_t travel = track.height - thumbHeight;

  const int32_t thumbOffset = static_cast<int32_t>(
      static_cast<int64_t>(travel) * _scrollOffset / maximum);

  return {track.x, track.y + thumbOffset, track.width, thumbHeight};
}

void ScrollPanel::renderScrollbar(Renderer &renderer) const {
  const Rect track = scrollbarBounds();

  if (track.isEmpty()) {
    return;
  }

  renderer.fillRect(track, _scrollbarTrackColor);

  const Rect thumb = scrollbarThumbBounds();

  if (!thumb.isEmpty()) {
    renderer.fillRect(thumb, _scrollbarThumbColor);
  }
}

void ScrollPanel::setFocused(bool focused) { _focused = focused; }

bool ScrollPanel::isFocused() const { return _focused; }

bool ScrollPanel::handleEvent(const input::KeyEvent &event) {
  if (!isVisible() || !_focused || !canScroll()) {
    return false;
  }

  if (event.action != hal::KeyAction::Pressed &&
      event.action != hal::KeyAction::Repeat) {
    return false;
  }

  constexpr uint8_t blockedModifiers =
      input::modifier::Ctrl | input::modifier::Alt | input::modifier::Opt;

  if ((event.modifiers & blockedModifiers) != 0) {
    return false;
  }

  switch (event.key) {
  case input::Key::Up:
    return scrollUp();

  case input::Key::Down:
    return scrollDown();

  default:
    return false;
  }
}
} // namespace pocketops::ui
