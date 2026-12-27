#include "hal/Canvas.h"
#include "fonts/PocketOpsMono.h"

#include <M5Cardputer.h>
#include <new>

namespace pocketops::hal {

    class Canvas::Impl {
    public:
        M5Canvas sprite{&M5Cardputer.Display};
    };

    Canvas::~Canvas() {
        if (_impl) {
            M5Cardputer.Display.waitDMA();
            delete _impl;
        }
    }

    bool Canvas::begin(int32_t width, int32_t height) {
        if (_impl) {
            return false;
        }

        if (width <= 0 || height <= 0) {
            return false;
        }

        _impl = new (std::nothrow) Impl();

        if (!_impl) {
            return false;
        }

        auto& sprite = _impl->sprite;

        sprite.setPsram(false);
        sprite.setColorDepth(16);

        if (!sprite.createSprite(width, height)) {
            delete _impl;
            _impl = nullptr;
            return false;
        }

        if (!sprite.loadFont(
            pocketops::fonts::PocketOpsMono14
        )) {
            delete _impl;
            _impl = nullptr;
            return false;
        }

        sprite.setTextSize(1);
        sprite.fillSprite(0x0000);
        sprite.setTextDatum(lgfx::textdatum_t::top_left);
        sprite.setTextWrap(false, false);

        return true;
    }

    void Canvas::clear(uint16_t color) {
        _impl->sprite.fillSprite(color);
    }

    void Canvas::present() {
        _impl->sprite.pushSprite(0, 0);
        M5Cardputer.Display.waitDMA();
    }

    int32_t Canvas::width() const {
        return _impl->sprite.width();
    }

    int32_t Canvas::height() const {
        return _impl->sprite.height();
    }

    uint32_t Canvas::bufferSize() const {
        return _impl->sprite.bufferLength();
    }

    void Canvas::drawPixel(
        int32_t x, int32_t y,
        uint16_t color
    ) {
        _impl->sprite.drawPixel(x, y, color);
    }

    void Canvas::drawLine(
        int32_t x0, int32_t y0,
        int32_t x1, int32_t y1,
        uint16_t color
    ) {
        _impl->sprite.drawLine(
            x0, y0, x1, y1, color
        );
    }

    void Canvas::drawRect(
        int32_t x, int32_t y,
        int32_t w, int32_t h,
        uint16_t color
    ) {
        _impl->sprite.drawRect(x, y, w, h, color);
    }

    void Canvas::fillRect(
        int32_t x, int32_t y,
        int32_t w, int32_t h,
        uint16_t color
    ) {
        _impl->sprite.fillRect(x, y, w, h, color);
    }

    void Canvas::drawRoundRect(
        int32_t x, int32_t y,
        int32_t w, int32_t h,
        int32_t radius,
        uint16_t color
    ) {
        _impl->sprite.drawRoundRect(
            x, y, w, h, radius, color
        );
    }

    void Canvas::fillRoundRect(
        int32_t x, int32_t y,
        int32_t w, int32_t h,
        int32_t radius,
        uint16_t color
    ) {
        _impl->sprite.fillRoundRect(
            x, y, w, h, radius, color
        );
    }

    void Canvas::drawCircle(
        int32_t x, int32_t y,
        int32_t radius,
        uint16_t color
    ) {
        _impl->sprite.drawCircle(
            x, y, radius, color
        );
    }

    void Canvas::fillCircle(
        int32_t x, int32_t y,
        int32_t radius,
        uint16_t color
    ) {
        _impl->sprite.fillCircle(
            x, y, radius, color
        );
    }

    void Canvas::setCursor(int32_t x, int32_t y) {
        _impl->sprite.setCursor(x, y);
    }

    void Canvas::setTextColor(
        uint16_t foreground,
        uint16_t background
    ) {
        _impl->sprite.setTextColor(
            foreground, background
        );
    }

    void Canvas::print(const char* text) {
        _impl->sprite.print(text);
    }

    void Canvas::println(const char* text) {
        _impl->sprite.println(text);
    }

    int32_t Canvas::textWidth(const char* text) {
    return _impl->sprite.textWidth(text);
    }

    int32_t Canvas::fontHeight() const {
        return _impl->sprite.fontHeight();
    }

    void Canvas::drawText(
        int32_t x,
        int32_t y,
        const char* text
    ) {
        _impl->sprite.drawString(text, x, y);
    }

    void Canvas::setClipRect(
        int32_t x,
        int32_t y,
        int32_t width,
        int32_t height
    ) {
        _impl->sprite.setClipRect(x, y, width, height);
    }

    void Canvas::clearClipRect() {
        _impl->sprite.clearClipRect();
    }
}