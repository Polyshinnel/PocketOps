#pragma once

#include <cstdint>

#include "ui/Renderer.h"
#include "ui/geometry/Orientation.h"

namespace pocketops::ui {

class ProgressBar {
    public:
        explicit ProgressBar(
            const Rect& bounds,
            Orientation orientation = Orientation::Horizontal
        );

        void setBounds(const Rect& bounds);
        const Rect& bounds() const;

        bool setRange(int32_t minimum, int32_t maximum);

        int32_t minimum() const;
        int32_t maximum() const;

        void setValue(int32_t value);
        int32_t value() const;

        uint8_t percentage() const;

        void setOrientation(Orientation orientation);

        void setFillColor(uint16_t color);
        void setBackgroundColor(uint16_t color);
        void setBorderColor(uint16_t color);
        void setBorderVisible(bool visible);

        void setVisible(bool visible);
        bool isVisible() const;

        void render(Renderer& renderer) const;

    private:
        Rect _bounds;

        int32_t _minimum = 0;
        int32_t _maximum = 100;
        int32_t _value = 0;

        uint16_t _fillColor = theme::Accent;
        uint16_t _backgroundColor = theme::Surface;
        uint16_t _borderColor = theme::Border;

        Orientation _orientation;

        bool _borderVisible = true;
        bool _visible = true;

        int32_t filledLength(int32_t length) const;
    };

}