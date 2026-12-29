#include "diagnostics/RenderDiagnostics.h"

#include <Arduino.h>

namespace pocketops::diagnostics::renderer {

Snapshot capture(ui::Renderer& renderer)
{
    return {
        renderer.bounds().size(),
        renderer.measureText("PocketOps"),
        renderer.measureText("Привет"),
        renderer.measureText("Hello!")
    };
}

void print(const Snapshot& snapshot)
{
    Serial.println("=== RENDERER DIAGNOSTICS ===");

    Serial.printf(
        "Display: %ld x %ld px\n",
        static_cast<long>(snapshot.display.width),
        static_cast<long>(snapshot.display.height)
    );

    Serial.printf(
        "Font height: %ld px\n",
        static_cast<long>(snapshot.latin.height)
    );

    Serial.printf(
        "PocketOps: %ld px\n",
        static_cast<long>(snapshot.latin.width)
    );

    Serial.printf(
        "Cyrillic (6 chars): %ld px\n",
        static_cast<long>(snapshot.cyrillic.width)
    );

    Serial.printf(
        "ASCII (6 chars): %ld px\n",
        static_cast<long>(snapshot.ascii.width)
    );

    Serial.println("============================");
}

void print(ui::Renderer& renderer)
{
    print(capture(renderer));
}

}