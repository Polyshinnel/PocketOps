#include "input/KeyRepeat.h"

namespace pocketops::input {

    bool KeyRepeat::isRepeatable(
        const KeyEvent& event
    ) const {
        if (event.modifiers &
            (modifier::Ctrl | modifier::Alt | modifier::Opt)) {
            return false;
        }

        switch (event.key) {
            case Key::Character:
            case Key::Backspace:
            case Key::Delete:
            case Key::Up:
            case Key::Down:
            case Key::Left:
            case Key::Right:
                return true;

            default:
                return false;
        }
    }

    void KeyRepeat::handle(const KeyEvent& event) {
        if (event.action == hal::KeyAction::Pressed) {
            if (!isRepeatable(event)) {
                return;
            }

            _event = event;
            _active = true;

            _lastTimestamp = event.timestamp;
            _interval = InitialDelay;
        }

        if (event.action == hal::KeyAction::Released) {
            if (_active &&
                event.physicalId == _event.physicalId) {
                _active = false;
            }
        }
    }

    bool KeyRepeat::pollEvent(
        uint32_t now,
        uint8_t modifiers,
        KeyEvent& event
    ) {
        if (!_active) {
            return false;
        }

        if (modifiers &
            (modifier::Ctrl | modifier::Alt | modifier::Opt)) {
            _active = false;
            return false;
        }

        if (now - _lastTimestamp < _interval) {
            return false;
        }

        _lastTimestamp = now;
        _interval = RepeatInterval;

        event = _event;

        event.action = hal::KeyAction::Repeat;
        event.timestamp = now;
        event.modifiers = modifiers;

        return true;
    }

}