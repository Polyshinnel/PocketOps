#include <Arduino.h>

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Color.h"
#include "input/InputManager.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;
pocketops::input::InputManager input;


namespace color = pocketops::hal::color;

void setup() {
    hardware.begin();

    Serial.begin(115200);

    if (!display.begin()) {
        Serial.println("Display initialization failed");
        return;
    }

    display.clear(color::Black);
    display.setCursor(0, 0);

    display.setTextColor(color::Green);
    display.println("PocketOps v0.0.1");

    display.setTextColor(color::White);
    display.println("Системная информация");

    display.setTextColor(color::Cyan);
    display.println("Дисплей: OK");

    display.setTextColor(color::Yellow);
    display.println("Шрифт: OK");

    display.setTextColor(color::White);
    display.println("HAL: работает");

    Serial.printf(
        "Display: %ld x %ld\n",
        static_cast<long>(display.width()),
        static_cast<long>(display.height())
    );

    Serial.println("PocketOps initialized");
}

void printKeyEvent(
    const pocketops::input::KeyEvent& event
) {
    Serial.printf(
        "[%lu ms] ID=%u Key=%u Action=%u Char=U+%04lX Mod=0x%02X\n",
        static_cast<unsigned long>(event.timestamp),
        static_cast<unsigned>(event.physicalId),
        static_cast<unsigned>(event.key),
        static_cast<unsigned>(event.action),
        static_cast<unsigned long>(event.character),
        static_cast<unsigned>(event.modifiers)
    );
}

void loop() {
    hardware.update();
    input.update();

    pocketops::input::KeyEvent event;

    while (input.pollEvent(event)) {
        printKeyEvent(event);
    }

    delay(1);
}