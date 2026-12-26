#include "input/InputManager.h"

#include <Arduino.h>

namespace pocketops::input {

    void InputManager::update() {
        _keyboard.update();
    }

    bool InputManager::pollEvent(KeyEvent& event) {
        hal::PhysicalKeyEvent physical;

        while (_keyboard.pollEvent(physical)) {
            if (!_mapper.translate(physical, event)) {
                continue;
            }

            _repeat.handle(event);

            return true;
        }

        return _repeat.pollEvent(
            millis(),
            _mapper.modifiers(),
            event
        );
    }

    uint8_t InputManager::modifiers() const {
        return _mapper.modifiers();
    }

}