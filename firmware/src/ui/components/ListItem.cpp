#include "ui/components/ListItem.h"

#include <algorithm>

namespace pocketops::ui {

    ListItem::ListItem(
        const char* text,
        const char* detail
    )
        : _text(text ? text : ""),
        _detail(detail ? detail : "")
    {
    }

    void ListItem::setText(const char* text)
    {
        _text = text ? text : "";
    }

    const char* ListItem::text() const
    {
        return _text;
    }

    void ListItem::setDetail(const char* detail)
    {
        _detail = detail ? detail : "";
    }

    const char* ListItem::detail() const
    {
        return _detail;
    }

    void ListItem::setDetailColor(uint16_t color)
    {
        _detailColor = color;
    }

    void ListItem::setEnabled(bool enabled)
    {
        _enabled = enabled;
    }

    bool ListItem::isEnabled() const
    {
        return _enabled;
    }

    void ListItem::render(
        Renderer& renderer,
        const Rect& bounds,
        bool selected
    ) const
    {
        if (bounds.isEmpty()) {
            return;
        }

        uint16_t background = theme::Background;
        uint16_t foreground = theme::Text;
        uint16_t detailColor = _detailColor;

        if (!_enabled) {
            foreground = theme::Disabled;
            detailColor = theme::Disabled;
        } else if (selected) {
            background = theme::Accent;
            foreground = theme::OnAccent;
            detailColor = theme::OnAccent;
        }

        renderer.fillRect(bounds, background);

        const Rect content = bounds.inset(3);

        if (content.isEmpty()) {
            return;
        }

        Rect textBounds = content;

        if (_detail[0] != '\0') {
            const Size detailSize =
                renderer.measureText(_detail);

            const int32_t detailWidth = std::min(
                detailSize.width,
                content.width / 2
            );

            const Rect detailBounds{
                content.right() - detailWidth,
                content.y,
                detailWidth,
                content.height
            };

            renderer.drawText(
                detailBounds,
                _detail,
                detailColor,
                background,
                TextAlign::Right
            );

            textBounds.width = std::max<int32_t>(
                0,
                content.width - detailWidth - 6
            );
        }

        renderer.drawText(
            textBounds,
            _text,
            foreground,
            background,
            TextAlign::Left
        );
    }

}