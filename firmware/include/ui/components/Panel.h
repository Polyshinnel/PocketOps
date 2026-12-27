#pragma once

#include <cstdint>

#include "ui/Renderer.h"

namespace pocketops::ui {

class Panel {
    public:
        explicit Panel(const Rect& bounds);

        void setBounds(const Rect& bounds);
        const Rect& bounds() const;
        Rect contentBounds() const;

        void setBackgroundColor(uint16_t color);
        void setBorderColor(uint16_t color);
        void setBorderVisible(bool visible);

        void setRadius(int32_t radius);
        void setPadding(int32_t padding);

        void setVisible(bool visible);
        bool isVisible() const;

        void render(Renderer& renderer) const;

    private:
        Rect _bounds;

        int32_t _radius = 4;
        int32_t _padding = 4;

        uint16_t _backgroundColor = theme::Surface;
        uint16_t _borderColor = theme::Border;

        bool _borderVisible = true;
        bool _visible = true;
    };

}