#pragma once

#include <cstdint>

#include "ui/Renderer.h"

namespace pocketops::ui {

class Label {
public:
    Label(const Rect& bounds, const char* text = "");

    void setBounds(const Rect& bounds);
    const Rect& bounds() const;

    void setText(const char* text);
    const char* text() const;

    void setTextColor(uint16_t color);
    void setBackgroundColor(uint16_t color);

    void setAlignment(
        TextAlign horizontal,
        VerticalAlign vertical = VerticalAlign::Center
    );

    void setVisible(bool visible);
    bool isVisible() const;

    void render(Renderer& renderer) const;

    private:
        Rect _bounds;
        const char* _text;

        uint16_t _textColor = theme::Text;
        uint16_t _backgroundColor = theme::Background;

        TextAlign _horizontal = TextAlign::Left;
        VerticalAlign _vertical = VerticalAlign::Center;

        bool _visible = true;
    };

}