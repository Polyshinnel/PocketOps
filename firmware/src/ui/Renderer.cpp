#include "ui/Renderer.h"

#include <algorithm>

namespace pocketops::ui {

Renderer::Renderer(hal::Canvas &canvas) : _canvas(canvas) {}

void Renderer::beginFrame(uint16_t background) {
  _clipDepth = 0;
  _translationDepth = 0;

  _canvas.clearClipRect();

  _canvas.clear(background);
}

void Renderer::endFrame() {
  _clipDepth = 0;
  _translationDepth = 0;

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

  const Rect target = translate(rect);

  const Rect clipped = currentClip().intersection(target);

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

  from = translate(from);
  to = translate(to);

  _canvas.drawLine(from.x, from.y, to.x, to.y, color);
}

void Renderer::drawRect(const Rect &rect, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect target = translate(rect);

  _canvas.drawRect(target.x, target.y, target.width, target.height, color);
}

void Renderer::fillRect(const Rect &rect, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect target = translate(rect);

  _canvas.fillRect(target.x, target.y, target.width, target.height, color);
}

void Renderer::drawRoundRect(const Rect &rect, int32_t radius, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect target = translate(rect);

  radius =
      std::clamp(radius, int32_t{0}, std::min(target.width, target.height) / 2);

  _canvas.drawRoundRect(target.x, target.y, target.width, target.height, radius,
                        color);
}

void Renderer::fillRoundRect(const Rect &rect, int32_t radius, uint16_t color) {
  if (rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect target = translate(rect);

  radius =
      std::clamp(radius, int32_t{0}, std::min(target.width, target.height) / 2);

  _canvas.fillRoundRect(target.x, target.y, target.width, target.height, radius,
                        color);
}

void Renderer::drawText(const Rect &rect, const char *text, uint16_t foreground,
                        uint16_t background, TextAlign horizontal,
                        VerticalAlign vertical) {
  if (text == nullptr || rect.isEmpty() || !canDraw()) {
    return;
  }

  const Rect target = translate(rect);

  const Rect clip = currentClip().intersection(target);

  if (clip.isEmpty()) {
    return;
  }

  const Size textSize = measureText(text);

  int32_t x = target.x;
  int32_t y = target.y;

  switch (horizontal) {
  case TextAlign::Left:
    break;

  case TextAlign::Center:
    x += (target.width - textSize.width) / 2;
    break;

  case TextAlign::Right:
    x += target.width - textSize.width;
    break;
  }

  switch (vertical) {
  case VerticalAlign::Top:
    break;

  case VerticalAlign::Center:
    y += (target.height - textSize.height) / 2;
    break;

  case VerticalAlign::Bottom:
    y += target.height - textSize.height;
    break;
  }

  _canvas.setClipRect(clip.x, clip.y, clip.width, clip.height);

  _canvas.setTextColor(foreground, background);

  _canvas.drawText(x, y, text);

  applyClip();
}

Point Renderer::currentTranslation() const {
  if (_translationDepth == 0) {
    return {0, 0};
  }

  return _translationStack[_translationDepth - 1];
}

std::size_t Renderer::translationDepth() const { return _translationDepth; }

bool Renderer::pushTranslation(int32_t x, int32_t y) {
  if (_translationDepth >= MaxTranslationDepth) {
    return false;
  }

  const Point current = currentTranslation();

  _translationStack[_translationDepth] = {current.x + x, current.y + y};

  ++_translationDepth;

  return true;
}

bool Renderer::popTranslation() {
  if (_translationDepth == 0) {
    return false;
  }

  --_translationDepth;

  return true;
}

Point Renderer::translate(const Point &point) const {
  const Point offset = currentTranslation();

  return {point.x + offset.x, point.y + offset.y};
}

Rect Renderer::translate(const Rect &rect) const {
  const Point offset = currentTranslation();

  return rect.translated(offset.x, offset.y);
}
} // namespace pocketops::ui
