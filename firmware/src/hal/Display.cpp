#include "hal/Display.h"
#include "fonts/PocketOpsMono.h"

#include <M5Cardputer.h>

namespace pocketops::hal {
    bool Display::begin() {
        auto& display = M5Cardputer.Display;

        display.setRotation(0);
        display.setTextSize(1);
        display.fillScreen(TFT_BLACK);

        return display.loadFont(
            pocketops::fonts::PocketOpsMono14
        );
    }

    void Display::clear(uint16_t color) {
        M5Cardputer.Display.fillScreen(color);
    }

    void Display::setCursor(int32_t x, int32_t y) {
        M5Cardputer.Display.setCursor(x, y);
    }

    void Display::setTextColor(
        uint16_t foreground,
        uint16_t background
    ) {
        M5Cardputer.Display.setTextColor(
            foreground,
            background
        );
    }

    void Display::print(const char* text) {
        M5Cardputer.Display.print(text);
    }

    void Display::println(const char* text) {
        M5Cardputer.Display.println(text);
    }

    int32_t Display::width() const {
        return M5Cardputer.Display.width();
    }

    int32_t Display::height() const {
        return M5Cardputer.Display.height();
    }

    void Display::setBrightness(uint8_t brightness) {
        M5Cardputer.Display.setBrightness(brightness);
    }

    uint8_t Display::brightness() const {
        return M5Cardputer.Display.getBrightness();
    }

    void Display::sleep() {
        M5Cardputer.Display.sleep();
    }

    void Display::wakeup() {
        M5Cardputer.Display.wakeup();
    }
}