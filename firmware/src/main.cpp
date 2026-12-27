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
#include "ui/Renderer.h"
#include "ui/components/Label.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;
pocketops::hal::Canvas canvas;
pocketops::ui::Renderer renderer(canvas);
pocketops::hal::Power power;
pocketops::hal::Speaker speaker;
pocketops::input::InputManager input;


namespace color = pocketops::hal::color;
namespace theme = pocketops::ui::theme;
bool systemReady = false;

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


void testRenderer() {
    using namespace pocketops::ui;

    renderer.beginFrame();

    renderer.fillRect(
        {0, 0, 240, 20},
        theme::Surface
    );

    renderer.drawText(
        {4, 0, 232, 20},
        "PocketOps Renderer",
        theme::Accent,
        theme::Surface
    );

    const Rect left{4, 24, 232, 20};
    const Rect center{4, 48, 232, 20};
    const Rect right{4, 72, 232, 20};
    const Rect clipped{4, 96, 120, 20};

    renderer.drawRect(left, theme::Border);
    renderer.drawRect(center, theme::Border);
    renderer.drawRect(right, theme::Border);
    renderer.drawRect(clipped, theme::Border);

    renderer.drawText(
        left.inset(2),
        "Слева"
    );

    renderer.drawText(
        center.inset(2),
        "По центру",
        theme::Text,
        theme::Background,
        TextAlign::Center
    );

    renderer.drawText(
        right.inset(2),
        "Справа",
        theme::Text,
        theme::Background,
        TextAlign::Right
    );

    renderer.drawText(
        clipped.inset(2),
        "Очень длинная строка",
        theme::Warning
    );

    renderer.drawText(
        {4, 118, 232, 16},
        "UI-05 Renderer",
        theme::TextMuted
    );

    renderer.endFrame();
}

void printRendererInfo() {
    const auto latin = renderer.measureText("PocketOps");
    const auto cyrillic = renderer.measureText("Привет");
    const auto ascii = renderer.measureText("Hello!");

    Serial.println("=== RENDERER DIAGNOSTICS ===");

    Serial.printf(
        "Font height: %ld px\n",
        static_cast<long>(latin.height)
    );

    Serial.printf(
        "PocketOps: %ld px\n",
        static_cast<long>(latin.width)
    );

    Serial.printf(
        "Cyrillic (6 chars): %ld px\n",
        static_cast<long>(cyrillic.width)
    );

    Serial.printf(
        "ASCII (6 chars): %ld px\n",
        static_cast<long>(ascii.width)
    );

    Serial.println("============================");
}


void testLabel()
{
    using namespace pocketops::ui;

    renderer.beginFrame();

    Label title({0, 0, 240, 24}, "PocketOps");
    title.setTextColor(theme::Accent);
    title.setAlignment(TextAlign::Center);

    Label left({8, 28, 224, 20}, "Слева");

    Label center({8, 50, 224, 20}, "По центру");
    center.setAlignment(TextAlign::Center);

    Label right({8, 72, 224, 20}, "Справа");
    right.setAlignment(TextAlign::Right);

    Label hidden({8, 94, 224, 20}, "Невидимый");
    hidden.setVisible(false);

    Label footer({0, 115, 240, 20}, "UI-06.1 Label");
    footer.setTextColor(theme::TextMuted);
    footer.setAlignment(TextAlign::Center);

    title.render(renderer);
    left.render(renderer);
    center.render(renderer);
    right.render(renderer);
    hidden.render(renderer);
    footer.render(renderer);

    renderer.endFrame();

    Serial.printf(
        "Label object size: %u bytes\n",
        static_cast<unsigned>(sizeof(Label))
    );
}

void setup() {
    hardware.begin();

    Serial.begin(115200);
    delay(1000);

    Serial.println("=== POCKETOPS BOOT ===");

    if (speaker.begin()) {
        Serial.println("[OK] Speaker initialized");
    } else {
        Serial.println("[WARN] Speaker initialization failed");
    }

    if (!display.begin()) {
        Serial.println("[ERROR] Display initialization failed");
        return;
    }

    Serial.println("[OK] Display initialized");

    if (!canvas.begin(display.width(), display.height())) {
        Serial.println("[ERROR] Canvas initialization failed");
        return;
    }

    Serial.printf(
        "[OK] Canvas initialized: %lu bytes\n",
        static_cast<unsigned long>(canvas.bufferSize())
    );

    Serial.println("[INFO] Starting renderer test");

    testLabel();
    printMemoryInfo();

    systemReady = true;

    Serial.println("[OK] System ready");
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
    if (!systemReady) {
        delay(1000);
        return;
    }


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
                    testLabel();
                    printRendererInfo();
                    printMemoryInfo();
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