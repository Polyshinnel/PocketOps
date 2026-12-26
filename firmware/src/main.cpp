#include <Arduino.h>

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Color.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;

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

void loop() {
    hardware.update();

    delay(10);
}