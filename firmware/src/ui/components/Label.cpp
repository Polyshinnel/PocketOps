#include "ui/components/Label.h"

namespace pocketops::ui {

    Label::Label(const Rect& bounds, const char* text)
        : _bounds(bounds),
        _text(text ? text : "")
    {
    }

    void Label::setBounds(const Rect& bounds)
    {
        _bounds = bounds;
    }

    const Rect& Label::bounds() const
    {
        return _bounds;
    }

    void Label::setText(const char* text)
    {
        _text = text ? text : "";
    }

    const char* Label::text() const
    {
        return _text;
    }

    void Label::setTextColor(uint16_t color)
    {
        _textColor = color;
    }

    void Label::setBackgroundColor(uint16_t color)
    {
        _backgroundColor = color;
    }

    void Label::setAlignment(
        TextAlign horizontal,
        VerticalAlign vertical
    )
    {
        _horizontal = horizontal;
        _vertical = vertical;
    }

    void Label::setVisible(bool visible)
    {
        _visible = visible;
    }

    bool Label::isVisible() const
    {
        return _visible;
    }

    void Label::render(Renderer& renderer) const
    {
        if (!_visible || _bounds.isEmpty()) {
            return;
        }

        renderer.drawText(
            _bounds,
            _text,
            _textColor,
            _backgroundColor,
            _horizontal,
            _vertical
        );
    }

}