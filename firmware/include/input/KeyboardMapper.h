#pragma once

#include "input/KeyEvent.h"

namespace pocketops::input {

    class KeyboardMapper {
    public:
        bool translate(
            const hal::PhysicalKeyEvent& physical,
            KeyEvent& event
        );

        uint8_t modifiers() const;

    private:
        uint8_t _modifiers = modifier::None;

        KeyEvent _activeKeys[56]{};

        KeyEvent resolve(uint8_t keyId) const;

        uint8_t modifierFor(Key key) const;
    };

}