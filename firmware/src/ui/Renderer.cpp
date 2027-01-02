#include "ui/Renderer.h"

#include <algorithm>

namespace pocketops::ui {

Renderer::Renderer(hal::Canvas &canvas) : _canvas(canvas) {}

void Renderer::beginFrame(uint16_t background) {
  _clipDepth = 0;

  _canvas.clearClipRect();

  _canvas.clear(background);
}

void Renderer::endFrame() {
  _clipDepth = 0;

  _canvas.clearClipRect();

  _canvas.present();
}

Rect Renderer::bounds() const {
  return {0, 0, _canvas.width(), _canvas.height()};
}

Rect Renderer::currentClip() const {
  if (_clipDepth == 0) {
    return bounds();
  }

  return _clipStack[_clipDepth - 1];
}

std::size_t Renderer::clipDepth() const { return _clipDepth; }

bool Renderer::pushClip(const Rect &rect) {
  if (_clipDepth >= MaxClipDepth) {
    return false;
  }

  const Rect clipped = currentClip().intersection(rect);

  _clipStack[_clipDepth] = clipped;

  ++_clipDepth;

  applyClip();

  return true;
}

bool Renderer::popClip() {
  if (_clipDepth == 0) {
    return false;
  }

  --_clipDepth;

  applyClip();

  return true;
}

void Renderer::applyClip() {
  if (_clipDepth == 0) {
    _canvas.clearClipRect();

    return;
  }

  const Rect clip = currentClip();

  if (clip.isEmpty()) {
    return;
  }

  _canvas.setClipRect(clip.x, clip.y, clip.width, clip.height);
}

bool Renderer::canDraw() const { return !currentClip().isEmpty(); }

Size Renderer::measureText(const char *text) {
  if (!text) {
    return {};
  }

  return {_canvas.textWidth(text), _canvas.fontHeight()};
}

void Renderer::drawLine(Point from, Point to, uint16_t color) {
  if (!canDraw()) {
    return;
  }

  _canvas.drawLine(from.x, from.y, to.x, to.y, color);
}

void Renderer::drawRect(const Rect &rect, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  _canvas.drawRect(rect.x, rect.y, rect.width, rect.height, color);
}

void Renderer::fillRect(const Rect &rect, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  _canvas.fillRect(rect.x, rect.y, rect.width, rect.height, color);
}

void Renderer::drawRoundRect(const Rect &rect, int32_t radius, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  radius =
      std::clamp(radius, int32_t{0}, std::min(rect.width, rect.height) / 2);

  _canvas.drawRoundRect(rect.x, rect.y, rect.width, rect.height, radius, color);
}

void Renderer::fillRoundRect(const Rect &rect, int32_t radius, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  radius =
      std::clamp(radius, int32_t{0}, std::min(rect.width, rect.height) / 2);

  _canvas.fillRoundRect(rect.x, rect.y, rect.width, rect.height, radius, color);
}

void Renderer::drawText(const Rect &rect, const char *text, uint16_t foreground,
                        uint16_t background, TextAlign horizontal,
                        VerticalAlign vertical) {
  if (text == nullptr || rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect clip = currentClip().intersection(rect);

  if (clip.isEmpty()) {
    return;
  }

  const Size textSize = measureText(text);

  int32_t x = rect.x;
  int32_t y = rect.y;

  switch (horizontal) {
  case TextAlign::Left:
    break;

  case TextAlign::Center:
    x += (rect.width - textSize.width) / 2;
    break;

  case TextAlign::Right:
    x += rect.width - textSize.width;
    break;
  }

  switch (vertical) {
  case VerticalAlign::Top:
    break;

  case VerticalAlign::Center:
    y += (rect.height - textSize.height) / 2;
    break;

  case VerticalAlign::Bottom:
    y += rect.height - textSize.height;
    break;
  }

  _canvas.setClipRect(clip.x, clip.y, clip.width, clip.height);

  _canvas.setTextColor(foreground, background);

  _canvas.drawText(x, y, text);

  applyClip();
}

} // namespace pocketops::ui
