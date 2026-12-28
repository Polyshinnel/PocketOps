#include "core/System.h"

#include <Arduino.h>

namespace pocketops::core {

bool System::begin()
{
    if (_state != SystemState::Uninitialized) {
        return isReady();
    }

    _state = SystemState::Initializing;

    _hardware.begin();

    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("[SYSTEM] Initializing");

    // Display

    if (!_display.begin()) {
        Serial.println("[ERROR] Display initialization failed");

        _state = SystemState::Failed;
        return false;
    }

    Serial.println("[OK] Display");

    // Canvas

    if (!_canvas.begin(
        _display.width(),
        _display.height()
    )) {
        Serial.println("[ERROR] Canvas initialization failed");

        _state = SystemState::Failed;
        return false;
    }

    Serial.println("[OK] Canvas");

    // Speaker

    _speakerAvailable = _speaker.begin();

    if (_speakerAvailable) {
        Serial.println("[OK] Speaker");
    } else {
        Serial.println("[WARN] Speaker unavailable");
    }

    // Final system state

    _state = _speakerAvailable
        ? SystemState::Ready
        : SystemState::Degraded;

    if (_state == SystemState::Ready) {
        Serial.println("[SYSTEM] Ready");
    } else {
        Serial.println("[SYSTEM] Ready with limitations");
    }

    return true;
}

void System::update()
{
    if (!isReady()) {
        return;
    }

    _hardware.update();
    _input.update();
}

SystemState System::state() const
{
    return _state;
}

bool System::isReady() const
{
    return _state == SystemState::Ready
        || _state == SystemState::Degraded;
}

bool System::isSpeakerAvailable() const
{
    return _speakerAvailable;
}

hal::Display& System::display()
{
    return _display;
}

hal::Canvas& System::canvas()
{
    return _canvas;
}

hal::Power& System::power()
{
    return _power;
}

hal::Speaker& System::speaker()
{
    return _speaker;
}

input::InputManager& System::input()
{
    return _input;
}

}