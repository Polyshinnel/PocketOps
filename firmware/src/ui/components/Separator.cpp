#include "ui/components/Separator.h"

#include <algorithm>

namespace pocketops::ui {

    Separator::Separator(
        const Rect& bounds,
        Orientation orientation
    )
        : _bounds(bounds),
        _orientation(orientation)
    {
    }

    void Separator::setBounds(const Rect& bounds)
    {
        _bounds = bounds;
    }

    const Rect& Separator::bounds() const
    {
        return _bounds;
    }

    void Separator::setOrientation(Orientation orientation)
    {
        _orientation = orientation;
    }

    void Separator::setColor(uint16_t color)
    {
        _color = color;
    }

    void Separator::setThickness(int32_t thickness)
    {
        _thickness = std::max<int32_t>(1, thickness);
    }

    void Separator::setVisible(bool visible)
    {
        _visible = visible;
    }

    bool Separator::isVisible() const
    {
        return _visible;
    }

    void Separator::render(Renderer& renderer) const
    {
        if (!_visible || _bounds.isEmpty()) {
            return;
        }

        Rect line = _bounds;

        if (_orientation == Orientation::Horizontal) {
            line.height = std::min(_thickness, _bounds.height);
            line.y += (_bounds.height - line.height) / 2;
        } else {
            line.width = std::min(_thickness, _bounds.width);
            line.x += (_bounds.width - line.width) / 2;
        }

        renderer.fillRect(line, _color);
    }

}