#pragma once

#include "core/SystemState.h"

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Canvas.h"
#include "hal/Power.h"
#include "hal/Speaker.h"

#include "input/InputManager.h"

namespace pocketops::core {

    class System {
        public:
            System() = default;

            System(const System&) = delete;
            System& operator=(const System&) = delete;

            bool begin();
            void update();

            SystemState state() const;
            bool isReady() const;
            bool isSpeakerAvailable() const;

            hal::Display& display();
            hal::Canvas& canvas();
            hal::Power& power();
            hal::Speaker& speaker();

            input::InputManager& input();

        private:
            SystemState _state = SystemState::Uninitialized;

            bool _speakerAvailable = false;

            hal::Hardware _hardware;
            hal::Display _display;
            hal::Canvas _canvas;
            hal::Power _power;
            hal::Speaker _speaker;

            input::InputManager _input;
    };

}