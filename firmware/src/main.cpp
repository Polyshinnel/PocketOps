#include <Arduino.h>
#include <M5Cardputer.h>
#include "hal/Hardware.h"
#include "fonts/PocketOpsMono.h"

pocketops::hal::Hardware hardware;

void setup()
{
    hardware.begin();

    Serial.begin(115200);

    auto& display = M5Cardputer.Display;

    display.fillScreen(TFT_BLACK);

    bool fontLoaded = display.loadFont(
        pocketops::fonts::PocketOpsMono14
    );

    Serial.printf(
        "Custom font: %s\n",
        fontLoaded ? "OK" : "FAILED"
    );

    Serial.printf(
        "Font size: %u bytes\n",
        static_cast<unsigned>(
            pocketops::fonts::PocketOpsMono14Size
        )
    );

    display.setTextSize(1);
    display.setTextColor(TFT_WHITE, TFT_BLACK);
    display.setCursor(4, 0);

    display.println("PocketOps v0.0.1");
    display.println("Системная информация");
    display.println("CPU: 240 MHz");
    display.println("Память: 320 KB");
    display.println("Сервер: доступен");
    display.println("Ёё Йй Ъъ Ыы Ьь");
    display.println("0123456789 {} []");
    display.println("U: 12.5 V | R: 100 Ω");

    Serial.println("PocketOps initialized");
    Serial.printf(
        "Display: %d x %d\n",
        M5Cardputer.Display.width(),
        M5Cardputer.Display.height()
    );
}

void loop()
{
    hardware.update();

    if (M5Cardputer.Keyboard.isChange()) {
        if (M5Cardputer.Keyboard.isPressed()) {
            auto status = M5Cardputer.Keyboard.keysState();

            for (auto key : status.word) {
                M5Cardputer.Display.print(key);
                Serial.print(key);
            }
        }
    }

    delay(10);
}