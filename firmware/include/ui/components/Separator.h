#pragma once

#include <cstdint>

#include "ui/Renderer.h"
#include "ui/geometry/Orientation.h"

namespace pocketops::ui {

class Separator {
public:
    explicit Separator(
        const Rect& bounds,
        Orientation orientation = Orientation::Horizontal
    );

    void setBounds(const Rect& bounds);
    const Rect& bounds() const;

    void setOrientation(Orientation orientation);
    void setColor(uint16_t color);
    void setThickness(int32_t thickness);

    void setVisible(bool visible);
    bool isVisible() const;

    void render(Renderer& renderer) const;

    private:
        Rect _bounds;

        int32_t _thickness = 1;
        uint16_t _color = theme::Border;

        Orientation _orientation;
        bool _visible = true;
    };

}