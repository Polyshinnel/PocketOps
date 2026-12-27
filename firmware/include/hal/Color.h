#pragma once

#include <cstdint>

namespace pocketops::hal::color {

    inline constexpr uint16_t Black  = 0x0000;
    inline constexpr uint16_t White  = 0xFFFF;
    inline constexpr uint16_t Red    = 0xF800;
    inline constexpr uint16_t Green  = 0x07E0;
    inline constexpr uint16_t Blue   = 0x001F;
    inline constexpr uint16_t Yellow = 0xFFE0;
    inline constexpr uint16_t Cyan   = 0x07FF;
    inline constexpr uint16_t Gray   = 0x8410;

    constexpr uint16_t rgb(
        uint8_t red,
        uint8_t green,
        uint8_t blue
    ) {
        return static_cast<uint16_t>(
            ((red & 0xF8) << 8) |
            ((green & 0xFC) << 3) |
            (blue >> 3)
        );
    }

    constexpr uint16_t fromHex(uint32_t value) {
        return rgb(
            static_cast<uint8_t>((value >> 16) & 0xFF),
            static_cast<uint8_t>((value >> 8) & 0xFF),
            static_cast<uint8_t>(value & 0xFF)
        );
    }
}