#pragma once

#include <cstdint>

namespace pocketops::hal {

    class Display {
    public:
        bool begin();

        void clear(uint16_t color = 0x0000);

        void setCursor(int32_t x, int32_t y);

        void setTextColor(
            uint16_t foreground,
            uint16_t background = 0x0000
        );

        void print(const char* text);
        void println(const char* text);

        int32_t width() const;
        int32_t height() const;

        void setBrightness(uint8_t brightness);
        uint8_t brightness() const;

        void sleep();
        void wakeup();
    };

}