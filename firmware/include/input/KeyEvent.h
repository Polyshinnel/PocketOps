#pragma once

#include <cstdint>
#include "hal/KeyEvent.h"

namespace pocketops::input {

    enum class Key : uint8_t {
        Unknown,
        Character,

        Enter,
        Escape,
        Backspace,
        Delete,
        Tab,

        Up,
        Down,
        Left,
        Right,

        Shift,
        Ctrl,
        Alt,
        Fn,
        Opt,

        F1,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12
    };

    namespace modifier {
        inline constexpr uint8_t None  = 0;
        inline constexpr uint8_t Shift = 1 << 0;
        inline constexpr uint8_t Ctrl  = 1 << 1;
        inline constexpr uint8_t Alt   = 1 << 2;
        inline constexpr uint8_t Fn    = 1 << 3;
        inline constexpr uint8_t Opt   = 1 << 4;
    }

    struct KeyEvent {
        Key key = Key::Unknown;
        hal::KeyAction action = hal::KeyAction::Pressed;
        char32_t character = U'\0';
        uint8_t modifiers = modifier::None;
        uint8_t physicalId = 0;
        uint32_t timestamp = 0;
    };

}