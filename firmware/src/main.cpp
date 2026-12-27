#include <Arduino.h>

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Color.h"
#include "input/InputManager.h"
#include "hal/Power.h"
#include "hal/Speaker.h"
#include "fonts/PocketOpsMono.h"
#include "hal/Canvas.h"
#include "ui/theme/Theme.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;
pocketops::hal::Canvas canvas;
pocketops::hal::Power power;
pocketops::hal::Speaker speaker;
pocketops::input::InputManager input;


namespace color = pocketops::hal::color;
namespace theme = pocketops::ui::theme;

void printMemoryInfo() {
    Serial.println("=== MEMORY DIAGNOSTICS ===");

    Serial.printf(
        "Heap size: %lu bytes\n",
        static_cast<unsigned long>(ESP.getHeapSize())
    );

    Serial.printf(
        "Free heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getFreeHeap())
    );

    Serial.printf(
        "Min free heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getMinFreeHeap())
    );

    Serial.printf(
        "Max alloc heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getMaxAllocHeap())
    );

    Serial.printf(
        "PSRAM size: %lu bytes\n",
        static_cast<unsigned long>(ESP.getPsramSize())
    );

    Serial.printf(
        "Free PSRAM: %lu bytes\n",
        static_cast<unsigned long>(ESP.getFreePsram())
    );

    Serial.println("==========================");
}


void testCanvas() {
    canvas.clear(theme::Background);

    canvas.fillRect(
        0, 0, canvas.width(), 20, theme::Surface
    );

    canvas.setTextColor(theme::Accent, theme::Surface);
    canvas.setCursor(4, 2);
    canvas.print("PocketOps");

    canvas.fillRect(4, 26, 232, 20, theme::Accent);

    canvas.setTextColor(theme::OnAccent, theme::Accent);
    canvas.setCursor(8, 28);
    canvas.print("Выбранный пункт");

    canvas.setTextColor(theme::Success, theme::Background);
    canvas.setCursor(8, 50);
    canvas.print("Успешная операция");

    canvas.setTextColor(theme::Warning, theme::Background);
    canvas.setCursor(8, 66);
    canvas.print("Предупреждение");

    canvas.setTextColor(theme::Error, theme::Background);
    canvas.setCursor(8, 82);
    canvas.print("Ошибка");

    canvas.setTextColor(theme::Info, theme::Background);
    canvas.setCursor(8, 98);
    canvas.print("Информация");

    canvas.drawLine(0, 116, 239, 116, theme::Border);

    canvas.setTextColor(theme::TextMuted, theme::Background);
    canvas.setCursor(4, 118);
    canvas.print("PocketOps UI-04");

    canvas.present();
}


void setup() {
    hardware.begin();

    Serial.begin(115200);

    if (speaker.begin()) {
        Serial.println("Speaker initialized");
    } else {
        Serial.println("Speaker initialization failed");
    }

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
    
    if (!canvas.begin(display.width(), display.height())) {
        Serial.println("Canvas initialization failed");
        return;
    }

    Serial.printf(
        "Canvas initialized: %lu bytes\n",
        static_cast<unsigned long>(canvas.bufferSize())
    );

    testCanvas();
    printMemoryInfo();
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
                
                case Key::F6:
                    Serial.printf(
                        "Canvas buffer: %lu bytes\n",
                        static_cast<unsigned long>(canvas.bufferSize())
                    );
                    speaker.tone(440, 500);
                    break;

                case Key::F7:
                    speaker.tone(1000, 500);
                    break;

                case Key::F8:
                    speaker.tone(2000, 500);
                    break;

                case Key::F9:
                    speaker.setVolume(32);
                    speaker.tone(1000, 500);
                    break;

                case Key::F10:
                    speaker.setVolume(128);
                    speaker.tone(1000, 500);
                    break;

                case Key::F11:
                    speaker.tone(1000, 5000);
                    break;

                case Key::F12:
                    speaker.stop();
                    break;

                default:
                    break;
            }
        }
    }

    delay(1);
}