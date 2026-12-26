#pragma once

#include "input/KeyEvent.h"

namespace pocketops::input {

    class KeyRepeat {
    public:
        void handle(const KeyEvent& event);

        bool pollEvent(
            uint32_t now,
            uint8_t modifiers,
            KeyEvent& event
        );

    private:
        static constexpr uint32_t InitialDelay = 400;
        static constexpr uint32_t RepeatInterval = 60;

        bool _active = false;

        KeyEvent _event{};

        uint32_t _lastTimestamp = 0;
        uint32_t _interval = InitialDelay;

        bool isRepeatable(const KeyEvent& event) const;
    };

}