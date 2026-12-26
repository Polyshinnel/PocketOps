#include <Arduino.h>

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Color.h"
#include "input/InputManager.h"
#include "hal/Power.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;
pocketops::hal::Power power;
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

void printPowerInfo() {
    const int32_t level = power.batteryLevel();
    const int32_t voltage = power.batteryVoltageMv();

    Serial.println("=== POWER DIAGNOSTICS ===");

    Serial.printf(
        "Battery level: %ld %%\n",
        static_cast<long>(level)
    );

    Serial.printf(
        "Battery voltage: %ld mV\n",
        static_cast<long>(voltage)
    );

    Serial.println("=========================");

    char buffer[48];

    display.clear(color::Black);
    display.setCursor(0, 0);

    display.setTextColor(color::Green);
    display.println("PocketOps v0.0.1");

    display.setTextColor(color::White);
    display.println("Система питания");
    display.println("");

    if (voltage > 0 && level >= 0 && level <= 100) {
        snprintf(
            buffer,
            sizeof(buffer),
            "Заряд: %ld%%",
            static_cast<long>(level)
        );

        display.println(buffer);
    } else {
        display.println("Заряд: N/A");
    }

    if (voltage > 0) {
        snprintf(
            buffer,
            sizeof(buffer),
            "Напряжение: %ld мВ",
            static_cast<long>(voltage)
        );

        display.println(buffer);
    } else {
        display.println("Напряжение: N/A");
    }
}


void loop() {
    hardware.update();
    input.update();

    pocketops::input::KeyEvent event;

    while (input.pollEvent(event)) {
        printKeyEvent(event);

        if (
            event.key == pocketops::input::Key::Enter &&
            event.action == pocketops::hal::KeyAction::Pressed
        ) {
            printPowerInfo();
        }

        if (event.action == pocketops::hal::KeyAction::Pressed) {
            using pocketops::input::Key;

            switch (event.key) {
                case Key::F1:
                    display.setBrightness(32);
                    break;

                case Key::F2:
                    display.setBrightness(128);
                    break;

                case Key::F3:
                    display.setBrightness(255);
                    break;

                case Key::F4:
                    display.sleep();
                    break;

                case Key::F5:
                    display.wakeup();
                    break;

                default:
                    break;
            }
        }
    }

    delay(1);
}