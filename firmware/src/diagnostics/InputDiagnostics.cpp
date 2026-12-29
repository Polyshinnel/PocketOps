#include "diagnostics/InputDiagnostics.h"

#include <Arduino.h>

namespace pocketops::diagnostics::input {

void print(
    const pocketops::input::KeyEvent& event
)
{
    Serial.printf(
        "[%lu ms] ID=%u Key=%u Action=%u "
        "Char=U+%04lX Mod=0x%02X\n",

        static_cast<unsigned long>(
            event.timestamp
        ),

        static_cast<unsigned>(
            event.physicalId
        ),

        static_cast<unsigned>(
            event.key
        ),

        static_cast<unsigned>(
            event.action
        ),

        static_cast<unsigned long>(
            event.character
        ),

        static_cast<unsigned>(
            event.modifiers
        )
    );
}

}