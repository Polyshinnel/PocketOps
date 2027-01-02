#include "development/tests/GraphicsTests.h"

#include <Arduino.h>

#include "ui/components/Label.h"
#include "ui/theme/Theme.h"

namespace pocketops::development::graphics {

using namespace pocketops::ui;

namespace theme = pocketops::ui::theme;

void testRenderer(ui::Renderer &renderer) {
  renderer.beginFrame();

  renderer.fillRect({0, 0, 240, 20}, theme::Surface);

  renderer.drawText({4, 0, 232, 20}, "PocketOps Renderer", theme::Accent,
                    theme::Surface);

  const Rect left{4, 24, 232, 20};
  const Rect center{4, 48, 232, 20};
  const Rect right{4, 72, 232, 20};
  const Rect clipped{4, 96, 120, 20};

  renderer.drawRect(left, theme::Border);
  renderer.drawRect(center, theme::Border);
  renderer.drawRect(right, theme::Border);
  renderer.drawRect(clipped, theme::Border);

  renderer.drawText(left.inset(2), "Слева");

  renderer.drawText(center.inset(2), "По центру", theme::Text,
                    theme::Background, TextAlign::Center);

  renderer.drawText(right.inset(2), "Справа", theme::Text, theme::Background,
                    TextAlign::Right);

  renderer.drawText(clipped.inset(2), "Очень длинная строка", theme::Warning);

  renderer.drawText({4, 118, 232, 16}, "UI-05 Renderer", theme::TextMuted);

  renderer.endFrame();
}

void testLabel(ui::Renderer &renderer) {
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

  Serial.printf("Label object size: %u bytes\n",
                static_cast<unsigned>(sizeof(Label)));
}

void testClipping(ui::Renderer &renderer) {
  using namespace ui;

  renderer.beginFrame();

  renderer.drawText({0, 0, 240, 20}, "UI-06.8 Clipping", theme::Accent,
                    theme::Background, TextAlign::Center);

  const Rect parent{10, 25, 150, 90};
  const Rect child{80, 45, 130, 50};

  renderer.fillRect(parent, theme::Surface);

  if (renderer.pushClip(parent)) {

    renderer.fillRect({0, 35, 240, 15}, theme::Info);

    if (renderer.pushClip(child)) {

      renderer.fillRect(renderer.bounds(), theme::Success);

      renderer.drawText({80, 50, 130, 30}, "PocketOps", theme::Background,
                        theme::Success);

      renderer.fillRect({0, 80, 240, 8}, theme::Warning);

      renderer.popClip();
    }

    renderer.fillRect({0, 100, 240, 8}, theme::Error);

    renderer.popClip();
  }

  renderer.drawRect(parent, theme::Text);
  renderer.drawRect(child, theme::TextMuted);

  renderer.fillRect({180, 100, 45, 15}, theme::Accent);

  // Empty clipping area test
  if (renderer.pushClip({300, 300, 10, 10})) {

    const Rect screen = renderer.bounds();

    renderer.drawLine({0, 0}, {239, 134}, theme::Error);

    renderer.drawRect(screen, theme::Error);
    renderer.fillRect(screen, theme::Error);

    renderer.drawRoundRect(screen, 10, theme::Error);

    renderer.fillRoundRect(screen, 10, theme::Error);

    renderer.drawText(screen, "CLIPPING ERROR");

    renderer.popClip();
  }

  renderer.endFrame();
}

void testClippingLogic(ui::Renderer &renderer) {
  using namespace ui;

  unsigned passed = 0;
  unsigned failed = 0;

  auto check = [&](bool condition, const char *name) {
    Serial.printf("%s: %s\n", name, condition ? "PASS" : "FAIL");

    if (condition) {
      ++passed;
    } else {
      ++failed;
    }
  };

  auto equals = [](const Rect &a, const Rect &b) {
    return a.x == b.x && a.y == b.y && a.width == b.width &&
           a.height == b.height;
  };

  Serial.println("=== CLIPPING LOGIC TEST ===");

  renderer.beginFrame();

  const Rect screen = renderer.bounds();
  const Rect parent{10, 10, 100, 80};
  const Rect child{50, 40, 100, 80};

  check(renderer.clipDepth() == 0, "Initial depth");

  check(equals(renderer.currentClip(), screen), "Initial screen bounds");

  check(!renderer.popClip(), "Empty stack protection");

  check(renderer.pushClip(parent), "Push parent");

  check(equals(renderer.currentClip(), parent), "Parent bounds");

  check(renderer.pushClip(child), "Push child");

  check(equals(renderer.currentClip(), {50, 40, 60, 50}),
        "Nested intersection");

  check(renderer.pushClip({200, 100, 20, 20}), "Push disjoint area");

  check(renderer.currentClip().isEmpty(), "Empty intersection");

  check(renderer.popClip(), "Pop empty area");

  check(equals(renderer.currentClip(), {50, 40, 60, 50}), "Restore child");

  renderer.popClip();

  check(equals(renderer.currentClip(), parent), "Restore parent");

  renderer.popClip();

  check(equals(renderer.currentClip(), screen), "Restore screen");

  bool capacityOk = true;

  for (std::size_t i = 0; i < Renderer::MaxClipDepth; ++i) {
    if (!renderer.pushClip(screen)) {
      capacityOk = false;
    }
  }

  check(capacityOk && renderer.clipDepth() == Renderer::MaxClipDepth,
        "Maximum depth");

  check(!renderer.pushClip(parent), "Overflow protection");

  check(renderer.clipDepth() == Renderer::MaxClipDepth &&
            equals(renderer.currentClip(), screen),
        "Overflow preserves state");

  renderer.drawText(parent, "Stack full");

  check(renderer.clipDepth() == Renderer::MaxClipDepth &&
            equals(renderer.currentClip(), screen),
        "Text preserves stack state");

  renderer.endFrame();

  check(renderer.clipDepth() == 0, "End frame resets stack");

  renderer.beginFrame();

  renderer.pushClip(parent);

  renderer.beginFrame();

  check(renderer.clipDepth() == 0 && equals(renderer.currentClip(), screen),
        "Begin frame resets stack");

  renderer.endFrame();

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.printf("Renderer size: %zu bytes\n", sizeof(ui::Renderer));

  Serial.println("===========================");
}

void testTranslation(ui::Renderer &renderer) {
  using namespace ui;

  renderer.beginFrame();

  renderer.drawText({0, 0, 240, 20}, "UI-06.9 Translation", theme::Accent,
                    theme::Background, TextAlign::Center);

  const Rect localRect{0, 0, 60, 25};

  // First coordinate system
  if (renderer.pushTranslation(10, 30)) {

    renderer.fillRect(localRect, theme::Info);

    renderer.drawText(localRect, "A", theme::Background, theme::Info,
                      TextAlign::Center);

    renderer.popTranslation();
  }

  // Second coordinate system
  if (renderer.pushTranslation(90, 30)) {

    renderer.fillRect(localRect, theme::Success);

    renderer.drawText(localRect, "B", theme::Background, theme::Success,
                      TextAlign::Center);

    // Nested translation
    if (renderer.pushTranslation(30, 30)) {

      renderer.fillRoundRect(localRect, 4, theme::Warning);

      renderer.drawText(localRect, "C", theme::Background, theme::Warning,
                        TextAlign::Center);

      renderer.popTranslation();
    }

    renderer.drawRect(localRect, theme::Text);

    renderer.popTranslation();
  }

  // Fixed viewport
  const Rect viewport{10, 95, 220, 30};

  renderer.fillRect(viewport, theme::Surface);

  if (renderer.pushClip(viewport)) {

    if (renderer.pushTranslation(15, 80)) {

      renderer.fillRect({0, 0, 210, 60}, theme::Info);

      renderer.drawText({0, 20, 210, 25}, "Fixed viewport", theme::Background,
                        theme::Info, TextAlign::Center);

      renderer.popTranslation();
    }

    renderer.popClip();
  }

  renderer.drawRect(viewport, theme::Text);

  // Verify restoration of screen coordinates
  renderer.fillRect({210, 30, 20, 20}, theme::Error);

  renderer.endFrame();
}

void testTranslationLogic(ui::Renderer &renderer) {
  using namespace ui;

  unsigned passed = 0;
  unsigned failed = 0;

  auto check = [&](bool condition, const char *name) {
    Serial.printf("%s: %s\n", name, condition ? "PASS" : "FAIL");

    if (condition) {
      ++passed;
    } else {
      ++failed;
    }
  };

  auto offsetEquals = [&](int32_t x, int32_t y) {
    const Point offset = renderer.currentTranslation();

    return offset.x == x && offset.y == y;
  };

  auto clipEquals = [&](const Rect &expected) {
    const Rect clip = renderer.currentClip();

    return clip.x == expected.x && clip.y == expected.y &&
           clip.width == expected.width && clip.height == expected.height;
  };

  Serial.println("=== TRANSLATION LOGIC TEST ===");

  renderer.beginFrame();

  check(renderer.translationDepth() == 0, "Initial depth");

  check(offsetEquals(0, 0), "Initial offset");

  check(!renderer.popTranslation(), "Empty stack protection");

  check(renderer.pushTranslation(20, 30), "Push translation");

  check(offsetEquals(20, 30), "Positive offset");

  check(renderer.pushTranslation(10, 15), "Push nested translation");

  check(offsetEquals(30, 45), "Accumulated offset");

  check(renderer.pushTranslation(-40, -50), "Push negative translation");

  check(offsetEquals(-10, -5), "Negative accumulated offset");

  check(renderer.popTranslation(), "Pop translation");

  check(offsetEquals(30, 45), "Restore nested offset");

  renderer.popTranslation();

  check(offsetEquals(20, 30), "Restore parent offset");

  renderer.popTranslation();

  check(offsetEquals(0, 0), "Restore screen coordinates");

  // Capacity test

  bool capacityOk = true;

  for (std::size_t i = 0; i < Renderer::MaxTranslationDepth; ++i) {
    if (!renderer.pushTranslation(1, 2)) {
      capacityOk = false;
    }
  }

  check(capacityOk &&
            renderer.translationDepth() == Renderer::MaxTranslationDepth,
        "Maximum depth");

  check(!renderer.pushTranslation(100, 100), "Overflow protection");

  check(offsetEquals(8, 16) &&
            renderer.translationDepth() == Renderer::MaxTranslationDepth,
        "Overflow preserves state");

  renderer.beginFrame();

  check(renderer.translationDepth() == 0 && offsetEquals(0, 0),
        "Begin frame resets translation");

  // Translation and clipping interaction

  renderer.pushTranslation(20, 30);

  check(renderer.pushClip({0, 0, 100, 60}), "Push translated clip");

  check(clipEquals({20, 30, 100, 60}), "Clip uses local coordinates");

  renderer.pushTranslation(10, -15);

  check(clipEquals({20, 30, 100, 60}), "Existing clip remains fixed");

  check(renderer.pushClip({0, 0, 50, 50}), "Push nested translated clip");

  check(clipEquals({30, 30, 50, 35}), "Translated clip intersection");

  renderer.popClip();

  check(clipEquals({20, 30, 100, 60}), "Restore fixed parent clip");

  renderer.popTranslation();

  check(clipEquals({20, 30, 100, 60}), "Pop translation preserves clip");

  renderer.popClip();

  check(offsetEquals(20, 30), "Pop clip preserves translation");

  renderer.endFrame();

  check(renderer.translationDepth() == 0 && offsetEquals(0, 0),
        "End frame resets translation");

  check(renderer.clipDepth() == 0, "End frame resets clipping");

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.printf("Renderer size: %zu bytes\n", sizeof(ui::Renderer));

  Serial.println("===============================");
}

} // namespace pocketops::development::graphics
