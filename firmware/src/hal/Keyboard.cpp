#include "hal/Keyboard.h"

#include <M5Cardputer.h>

namespace pocketops::hal {

    void Keyboard::update() {
        _previous = _current;
        _current = 0;

        const auto& keys =
            M5Cardputer.Keyboard.keyList();

        for (const auto& key : keys) {
            if (
                key.x < 0 || key.x >= 14 ||
                key.y < 0 || key.y >= 4
            ) {
                continue;
            }

            uint8_t index = key.y * 14 + key.x;

            _current |= (1ULL << index);
        }

        _pendingPressed = pressed();
        _pendingReleased = released();
        _timestamp = millis();
    }

    bool Keyboard::pollEvent(PhysicalKeyEvent& event) {
        if (_pendingReleased != 0) {
            uint8_t index =
                __builtin_ctzll(_pendingReleased);

            _pendingReleased &= ~(1ULL << index);

            event.keyId = index;
            event.action = KeyAction::Released;
            event.timestamp = _timestamp;

            return true;
        }

        if (_pendingPressed != 0) {
            uint8_t index =
                __builtin_ctzll(_pendingPressed);

            _pendingPressed &= ~(1ULL << index);

            event.keyId = index;
            event.action = KeyAction::Pressed;
            event.timestamp = _timestamp;

            return true;
        }

        return false;
    }

    uint64_t Keyboard::current() const {
        return _current;
    }

    uint64_t Keyboard::previous() const {
        return _previous;
    }

    uint64_t Keyboard::changed() const {
        return _current ^ _previous;
    }

    uint64_t Keyboard::pressed() const {
        return changed() & _current;
    }

    uint64_t Keyboard::released() const {
        return changed() & _previous;
    }

}