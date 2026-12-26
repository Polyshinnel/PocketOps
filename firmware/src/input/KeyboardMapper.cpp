#include "input/KeyboardMapper.h"

namespace pocketops::input {

    namespace {

        constexpr char32_t Normal[4][15] = {
            U"`1234567890-=\0",
            U"\0qwertyuiop[]\\",
            U"\0\0asdfghjkl;'\0",
            U"\0\0\0zxcvbnm,./ "
        };

        constexpr char32_t Shifted[4][15] = {
            U"~!@#$%^&*()_+\0",
            U"\0QWERTYUIOP{}|",
            U"\0\0ASDFGHJKL:\"\0",
            U"\0\0\0ZXCVBNM<>? "
        };

        constexpr Key FunctionKeys[12] = {
            Key::F1, Key::F2, Key::F3,
            Key::F4, Key::F5, Key::F6,
            Key::F7, Key::F8, Key::F9,
            Key::F10, Key::F11, Key::F12
        };

    }

    uint8_t KeyboardMapper::modifiers() const {
        return _modifiers;
    }

    uint8_t KeyboardMapper::modifierFor(Key key) const {
        switch (key) {
            case Key::Shift: return modifier::Shift;
            case Key::Ctrl:  return modifier::Ctrl;
            case Key::Alt:   return modifier::Alt;
            case Key::Fn:    return modifier::Fn;
            case Key::Opt:   return modifier::Opt;
            default:         return modifier::None;
        }
    }

    KeyEvent KeyboardMapper::resolve(uint8_t keyId) const {
        KeyEvent event{};

        event.physicalId = keyId;
        event.modifiers = _modifiers;

        switch (keyId) {
            case 28: event.key = Key::Fn;    return event;
            case 29: event.key = Key::Shift; return event;
            case 42: event.key = Key::Ctrl;  return event;
            case 43: event.key = Key::Opt;   return event;
            case 44: event.key = Key::Alt;   return event;
        }

        if (_modifiers & modifier::Fn) {
            switch (keyId) {
                case 0:  event.key = Key::Escape; return event;
                case 13: event.key = Key::Delete; return event;
                case 39: event.key = Key::Up;     return event;
                case 52: event.key = Key::Left;   return event;
                case 53: event.key = Key::Down;   return event;
                case 54: event.key = Key::Right;  return event;
            }

            if (keyId >= 1 && keyId <= 12) {
                event.key = FunctionKeys[keyId - 1];
            }

            return event;
        }

        switch (keyId) {
            case 13: event.key = Key::Backspace; return event;
            case 14: event.key = Key::Tab;       return event;
            case 41: event.key = Key::Enter;     return event;
        }

        const uint8_t x = keyId % 14;
        const uint8_t y = keyId / 14;

        const bool shifted = _modifiers & modifier::Shift;

        event.character = shifted
            ? Shifted[y][x]
            : Normal[y][x];

        if (event.character != U'\0') {
            event.key = Key::Character;
        }

        return event;
    }

    bool KeyboardMapper::translate(
        const hal::PhysicalKeyEvent& physical,
        KeyEvent& event
    ) {
        const uint8_t id = physical.keyId;

        if (id >= 56) {
            return false;
        }

        if (physical.action == hal::KeyAction::Pressed) {
            event = resolve(id);

            _modifiers |= modifierFor(event.key);

            _activeKeys[id] = event;
        } else {
            event = _activeKeys[id];

            if (physical.action == hal::KeyAction::Released) {
                _modifiers &= ~modifierFor(event.key);
                _activeKeys[id] = KeyEvent{};
            }
        }

        event.action = physical.action;
        event.timestamp = physical.timestamp;
        event.modifiers = _modifiers;
        event.physicalId = id;

        return event.key != Key::Unknown;
    }

}