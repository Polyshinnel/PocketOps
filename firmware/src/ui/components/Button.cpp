#include "ui/components/Button.h"

namespace pocketops::ui {

    Button::Button(
        const Rect& bounds,
        const char* text
    )
        : _bounds(bounds),
        _text(text ? text : "")
    {
    }

    void Button::setBounds(const Rect& bounds)
    {
        _bounds = bounds;
    }

    const Rect& Button::bounds() const
    {
        return _bounds;
    }

    void Button::setText(const char* text)
    {
        _text = text ? text : "";
    }

    const char* Button::text() const
    {
        return _text;
    }

    void Button::setFocused(bool focused)
    {
        _focused = focused;

        if (!_focused) {
            _pressed = false;
        }
    }

    bool Button::isFocused() const
    {
        return _focused;
    }

    void Button::setEnabled(bool enabled)
    {
        _enabled = enabled;

        if (!_enabled) {
            _pressed = false;
        }
    }

    bool Button::isEnabled() const
    {
        return _enabled;
    }

    void Button::setVisible(bool visible)
    {
        _visible = visible;

        if (!_visible) {
            _pressed = false;
        }
    }

    bool Button::isVisible() const
    {
        return _visible;
    }

    ButtonState Button::state() const
    {
        if (!_enabled) {
            return ButtonState::Disabled;
        }

        if (_pressed) {
            return ButtonState::Pressed;
        }

        if (_focused) {
            return ButtonState::Focused;
        }

        return ButtonState::Normal;
    }

    bool Button::handleEvent(
        const input::KeyEvent& event
    )
    {
        if (!_visible || !_enabled || !_focused) {
            return false;
        }

        if (event.key != input::Key::Enter) {
            return false;
        }

        switch (event.action) {
            case hal::KeyAction::Pressed:
                if (event.modifiers != input::modifier::None) {
                    return false;
                }

                _pressed = true;
                return false;

            case hal::KeyAction::Released: {
                const bool activated = _pressed;

                _pressed = false;

                return activated;
            }

            case hal::KeyAction::Repeat:
                return false;
        }

        return false;
    }

    void Button::render(Renderer& renderer) const
    {
        if (!_visible || _bounds.isEmpty()) {
            return;
        }

        uint16_t background = theme::Surface;
        uint16_t foreground = theme::Text;
        uint16_t border = theme::Border;

        switch (state()) {
            case ButtonState::Normal:
                break;

            case ButtonState::Focused:
                background = theme::Accent;
                foreground = theme::OnAccent;
                border = theme::Accent;
                break;

            case ButtonState::Pressed:
                background = theme::AccentPressed;
                foreground = theme::OnAccent;
                border = theme::Accent;
                break;

            case ButtonState::Disabled:
                foreground = theme::Disabled;
                break;
        }

        renderer.fillRoundRect(
            _bounds,
            4,
            background
        );

        renderer.drawRoundRect(
            _bounds,
            4,
            border
        );

        renderer.drawText(
            _bounds.inset(4),
            _text,
            foreground,
            background,
            TextAlign::Center,
            VerticalAlign::Center
        );
    }

}