#pragma once

#include <cstdint>

#include "ui/Renderer.h"

namespace pocketops::ui {

class ListItem {
    public:
        explicit ListItem(
            const char* text = "",
            const char* detail = ""
        );

        void setText(const char* text);
        const char* text() const;

        void setDetail(const char* detail);
        const char* detail() const;

        void setDetailColor(uint16_t color);

        void setEnabled(bool enabled);
        bool isEnabled() const;

        void render(
            Renderer& renderer,
            const Rect& bounds,
            bool selected = false
        ) const;

    private:
        const char* _text;
        const char* _detail;

        uint16_t _detailColor = theme::TextMuted;

        bool _enabled = true;
    };

}