#pragma once

#include <cstdint>

#include "ui/Renderer.h"
#include "input/KeyEvent.h"

namespace pocketops::ui {

    enum class ButtonState : uint8_t {
        Normal,
        Focused,
        Pressed,
        Disabled
    };

    class Button {
    public:
        explicit Button(
            const Rect& bounds,
            const char* text = ""
        );

        void setBounds(const Rect& bounds);
        const Rect& bounds() const;

        void setText(const char* text);
        const char* text() const;

        void setFocused(bool focused);
        bool isFocused() const;

        void setEnabled(bool enabled);
        bool isEnabled() const;

        void setVisible(bool visible);
        bool isVisible() const;

        ButtonState state() const;

        bool handleEvent(const input::KeyEvent& event);

        void render(Renderer& renderer) const;

    private:
        Rect _bounds;
        const char* _text;

        bool _focused = false;
        bool _pressed = false;
        bool _enabled = true;
        bool _visible = true;
    };

}