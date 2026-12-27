#pragma once

#include <cstdint>

namespace pocketops::hal {

    class Canvas {
    public:
        Canvas() = default;
        ~Canvas();

        Canvas(const Canvas&) = delete;
        Canvas& operator=(const Canvas&) = delete;

        bool begin(int32_t width, int32_t height);

        void clear(uint16_t color = 0x0000);
        void present();

        int32_t width() const;
        int32_t height() const;
        uint32_t bufferSize() const;

        void drawPixel(
            int32_t x, int32_t y,
            uint16_t color
        );

        void drawLine(
            int32_t x0, int32_t y0,
            int32_t x1, int32_t y1,
            uint16_t color
        );

        void drawRect(
            int32_t x, int32_t y,
            int32_t w, int32_t h,
            uint16_t color
        );

        void fillRect(
            int32_t x, int32_t y,
            int32_t w, int32_t h,
            uint16_t color
        );

        void drawRoundRect(
            int32_t x, int32_t y,
            int32_t w, int32_t h,
            int32_t radius,
            uint16_t color
        );

        void fillRoundRect(
            int32_t x, int32_t y,
            int32_t w, int32_t h,
            int32_t radius,
            uint16_t color
        );

        void drawCircle(
            int32_t x, int32_t y,
            int32_t radius,
            uint16_t color
        );

        void fillCircle(
            int32_t x, int32_t y,
            int32_t radius,
            uint16_t color
        );

        void setCursor(int32_t x, int32_t y);

        void setTextColor(
            uint16_t foreground,
            uint16_t background = 0x0000
        );

        void print(const char* text);
        void println(const char* text);

        int32_t textWidth(const char* text);
        int32_t fontHeight() const;

        void drawText(
            int32_t x,
            int32_t y,
            const char* text
        );

        void setClipRect(
            int32_t x,
            int32_t y,
            int32_t width,
            int32_t height
        );

        void clearClipRect();
    private:
        class Impl;
        Impl* _impl = nullptr;
    };
}