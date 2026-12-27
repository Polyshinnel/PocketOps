#pragma once

#include <cstdint>

#include "hal/Canvas.h"
#include "ui/geometry/Rect.h"
#include "ui/theme/Theme.h"

namespace pocketops::ui {

    enum class TextAlign : uint8_t {
        Left,
        Center,
        Right
    };

    enum class VerticalAlign : uint8_t {
        Top,
        Center,
        Bottom
    };

    class Renderer {
    public:
        explicit Renderer(hal::Canvas& canvas);

        void beginFrame(
            uint16_t background = theme::Background
        );

        void endFrame();

        Rect bounds() const;

        Size measureText(const char* text);

        void drawLine(
            Point from,
            Point to,
            uint16_t color
        );

        void drawRect(
            const Rect& rect,
            uint16_t color
        );

        void fillRect(
            const Rect& rect,
            uint16_t color
        );

        void drawRoundRect(
            const Rect& rect,
            int32_t radius,
            uint16_t color
        );

        void fillRoundRect(
            const Rect& rect,
            int32_t radius,
            uint16_t color
        );

        void drawText(
            const Rect& rect,
            const char* text,
            uint16_t foreground = theme::Text,
            uint16_t background = theme::Background,
            TextAlign horizontal = TextAlign::Left,
            VerticalAlign vertical = VerticalAlign::Center
        );

    private:
        hal::Canvas& _canvas;
    };

}