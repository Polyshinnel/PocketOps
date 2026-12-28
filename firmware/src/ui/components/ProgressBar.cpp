#include "ui/components/ProgressBar.h"

#include <algorithm>

namespace pocketops::ui {

ProgressBar::ProgressBar(
    const Rect& bounds,
    Orientation orientation
)
    : _bounds(bounds),
      _orientation(orientation)
{
}

void ProgressBar::setBounds(const Rect& bounds)
{
    _bounds = bounds;
}

const Rect& ProgressBar::bounds() const
{
    return _bounds;
}

bool ProgressBar::setRange(
    int32_t minimum,
    int32_t maximum
)
{
    if (minimum >= maximum) {
        return false;
    }

    _minimum = minimum;
    _maximum = maximum;

    setValue(_value);

    return true;
}

int32_t ProgressBar::minimum() const
{
    return _minimum;
}

int32_t ProgressBar::maximum() const
{
    return _maximum;
}

void ProgressBar::setValue(int32_t value)
{
    _value = std::clamp(
        value,
        _minimum,
        _maximum
    );
}

int32_t ProgressBar::value() const
{
    return _value;
}

uint8_t ProgressBar::percentage() const
{
    return static_cast<uint8_t>(
        filledLength(100)
    );
}

void ProgressBar::setOrientation(
    Orientation orientation
)
{
    _orientation = orientation;
}

void ProgressBar::setFillColor(uint16_t color)
{
    _fillColor = color;
}

void ProgressBar::setBackgroundColor(uint16_t color)
{
    _backgroundColor = color;
}

void ProgressBar::setBorderColor(uint16_t color)
{
    _borderColor = color;
}

void ProgressBar::setBorderVisible(bool visible)
{
    _borderVisible = visible;
}

void ProgressBar::setVisible(bool visible)
{
    _visible = visible;
}

bool ProgressBar::isVisible() const
{
    return _visible;
}

int32_t ProgressBar::filledLength(
    int32_t length
) const
{
    if (length <= 0) {
        return 0;
    }

    const int64_t range =
        static_cast<int64_t>(_maximum) - _minimum;

    const int64_t offset =
        static_cast<int64_t>(_value) - _minimum;

    return static_cast<int32_t>(
        offset * length / range
    );
}

void ProgressBar::render(Renderer& renderer) const
{
    if (!_visible || _bounds.isEmpty()) {
        return;
    }

    renderer.fillRect(
        _bounds,
        _backgroundColor
    );

    const Rect content = _borderVisible
        ? _bounds.inset(1)
        : _bounds;

    if (!content.isEmpty()) {
        Rect fill = content;

        if (_orientation == Orientation::Horizontal) {
            fill.width = filledLength(content.width);
        } else {
            fill.height = filledLength(content.height);

            fill.y = content.bottom() - fill.height;
        }

        if (!fill.isEmpty()) {
            renderer.fillRect(fill, _fillColor);
        }
    }

    if (_borderVisible) {
        renderer.drawRect(
            _bounds,
            _borderColor
        );
    }
}

}