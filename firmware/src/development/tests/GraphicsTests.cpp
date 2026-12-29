#include "development/tests/GraphicsTests.h"

#include <Arduino.h>

#include "ui/theme/Theme.h"
#include "ui/components/Label.h"

namespace pocketops::development::graphics {

using namespace pocketops::ui;

namespace theme = pocketops::ui::theme;

void testRenderer(ui::Renderer& renderer)
{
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

void testLabel(ui::Renderer& renderer)
{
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

}
