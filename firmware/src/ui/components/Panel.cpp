#include "ui/components/Panel.h"

#include <algorithm>

namespace pocketops::ui {

    Panel::Panel(const Rect& bounds)
        : _bounds(bounds)
    {
    }

    void Panel::setBounds(const Rect& bounds)
    {
        _bounds = bounds;
    }

    const Rect& Panel::bounds() const
    {
        return _bounds;
    }

    Rect Panel::contentBounds() const
    {
        const int32_t border = _borderVisible ? 1 : 0;

        return _bounds.inset(_padding + border);
    }

    void Panel::setBackgroundColor(uint16_t color)
    {
        _backgroundColor = color;
    }

    void Panel::setBorderColor(uint16_t color)
    {
        _borderColor = color;
    }

    void Panel::setBorderVisible(bool visible)
    {
        _borderVisible = visible;
    }

    void Panel::setRadius(int32_t radius)
    {
        _radius = std::max<int32_t>(0, radius);
    }

    void Panel::setPadding(int32_t padding)
    {
        _padding = std::max<int32_t>(0, padding);
    }

    void Panel::setVisible(bool visible)
    {
        _visible = visible;
    }

    bool Panel::isVisible() const
    {
        return _visible;
    }

    void Panel::render(Renderer& renderer) const
    {
        if (!_visible || _bounds.isEmpty()) {
            return;
        }

        if (_radius > 0) {
            renderer.fillRoundRect(
                _bounds,
                _radius,
                _backgroundColor
            );

            if (_borderVisible) {
                renderer.drawRoundRect(
                    _bounds,
                    _radius,
                    _borderColor
                );
            }
        } else {
            renderer.fillRect(_bounds, _backgroundColor);

            if (_borderVisible) {
                renderer.drawRect(_bounds, _borderColor);
            }
        }
    }

}