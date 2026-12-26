#pragma once

#include <cstdint>

namespace pocketops::hal {

    enum class KeyAction : uint8_t {
        Pressed,
        Released,
        Repeat
    };

    struct PhysicalKeyEvent {
        uint8_t keyId;
        KeyAction action;
        uint32_t timestamp;
    };

}