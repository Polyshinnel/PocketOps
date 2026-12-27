#pragma once

#include "hal/Color.h"

namespace pocketops::ui::theme {

    using hal::color::fromHex;

    // Основные поверхности
    inline constexpr uint16_t Background = fromHex(0x101418);
    inline constexpr uint16_t Surface    = fromHex(0x202830);
    inline constexpr uint16_t Border     = fromHex(0x35424C);

    // Текст
    inline constexpr uint16_t Text       = fromHex(0xDCE4E8);
    inline constexpr uint16_t TextMuted  = fromHex(0x84939E);

    // Активные элементы
    inline constexpr uint16_t Accent     = fromHex(0x58D68D);
    inline constexpr uint16_t OnAccent   = Background;

    // Состояния
    inline constexpr uint16_t Success    = fromHex(0x58D68D);
    inline constexpr uint16_t Warning    = fromHex(0xF0B44C);
    inline constexpr uint16_t Error      = fromHex(0xEF6461);
    inline constexpr uint16_t Info       = fromHex(0x64B5F6);

    inline constexpr uint16_t AccentPressed = fromHex(0x34945E);
    inline constexpr uint16_t Disabled = fromHex(0x65727C);

}