#pragma once

#include "hal/Keyboard.h"
#include "input/KeyboardMapper.h"
#include "input/KeyRepeat.h"

namespace pocketops::input {

    class InputManager {
    public:
        void update();

        bool pollEvent(KeyEvent& event);

        uint8_t modifiers() const;

    private:
        hal::Keyboard _keyboard;
        KeyboardMapper _mapper;
        KeyRepeat _repeat;
    };

}