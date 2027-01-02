#pragma once

#include <cstddef>
#include <cstdint>

#include "hal/Canvas.h"
#include "ui/geometry/Rect.h"
#include "ui/theme/Theme.h"

namespace pocketops::ui {

enum class TextAlign : uint8_t { Left, Center, Right };

enum class VerticalAlign : uint8_t { Top, Center, Bottom };

class Renderer {
public:
  explicit Renderer(hal::Canvas &canvas);

  static constexpr std::size_t MaxClipDepth = 8;

  bool pushClip(const Rect &rect);

  bool popClip();

  Rect currentClip() const;

  std::size_t clipDepth() const;

  static constexpr std::size_t MaxTranslationDepth = 8;

  bool pushTranslation(int32_t x, int32_t y);

  bool popTranslation();

  Point currentTranslation() const;

  std::size_t translationDepth() const;

  void beginFrame(uint16_t background = theme::Background);

  void endFrame();

  Rect bounds() const;

  Size measureText(const char *text);

  void drawLine(Point from, Point to, uint16_t color);

  void drawRect(const Rect &rect, uint16_t color);

  void fillRect(const Rect &rect, uint16_t color);

  void drawRoundRect(const Rect &rect, int32_t radius, uint16_t color);

  void fillRoundRect(const Rect &rect, int32_t radius, uint16_t color);

  void drawText(const Rect &rect, const char *text,
                uint16_t foreground = theme::Text,
                uint16_t background = theme::Background,
                TextAlign horizontal = TextAlign::Left,
                VerticalAlign vertical = VerticalAlign::Center);

private:
  hal::Canvas &_canvas;

  Rect _clipStack[MaxClipDepth]{};

  std::size_t _clipDepth = 0;

  void applyClip();

  bool canDraw() const;

  Point _translationStack[MaxTranslationDepth]{};

  std::size_t _translationDepth = 0;

  Point translate(const Point &point) const;

  Rect translate(const Rect &rect) const;
};

} // namespace pocketops::ui
