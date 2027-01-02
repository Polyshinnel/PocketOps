#include "development/tests/ComponentTests.h"

#include <Arduino.h>

#include "ui/theme/Theme.h"

#include "ui/components/Button.h"
#include "ui/components/Label.h"
#include "ui/components/List.h"
#include "ui/components/ListItem.h"
#include "ui/components/Panel.h"
#include "ui/components/ProgressBar.h"
#include "ui/components/Separator.h"

#include "diagnostics/MemoryDiagnostics.h"
#include "input/KeyEvent.h"

#include "ui/components/ScrollPanel.h"
#include <limits>

namespace pocketops::development::components {

using namespace pocketops::ui;

namespace theme = pocketops::ui::theme;
namespace memoryDiag = pocketops::diagnostics::memory;

void testComponents(ui::Renderer &renderer) {
  using namespace pocketops::ui;

  renderer.beginFrame();

  Label title({0, 0, 240, 24}, "PocketOps");
  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);

  Separator headerLine({8, 24, 224, 4});

  Panel cpuPanel({4, 32, 114, 76});
  Panel ramPanel({122, 32, 114, 76});

  const Rect cpu = cpuPanel.contentBounds();
  const Rect ram = ramPanel.contentBounds();

  Label cpuTitle({cpu.x, cpu.y, cpu.width, 20}, "CPU");

  Label cpuValue({cpu.x, cpu.y + 26, cpu.width, 24}, "240 MHz");

  Label ramTitle({ram.x, ram.y, ram.width, 20}, "RAM");

  char ramBuffer[24];

  snprintf(ramBuffer, sizeof(ramBuffer), "%lu KB",
           static_cast<unsigned long>(memoryDiag::capture().freeHeap / 1024));

  Label ramValue({ram.x, ram.y + 26, ram.width, 24}, ramBuffer);

  cpuTitle.setTextColor(theme::TextMuted);
  ramTitle.setTextColor(theme::TextMuted);

  cpuValue.setTextColor(theme::Accent);
  ramValue.setTextColor(theme::Accent);

  cpuTitle.setBackgroundColor(theme::Surface);
  cpuValue.setBackgroundColor(theme::Surface);
  ramTitle.setBackgroundColor(theme::Surface);
  ramValue.setBackgroundColor(theme::Surface);

  cpuTitle.setAlignment(TextAlign::Center);
  cpuValue.setAlignment(TextAlign::Center);
  ramTitle.setAlignment(TextAlign::Center);
  ramValue.setAlignment(TextAlign::Center);

  Separator cpuLine({cpu.x, cpu.y + 21, cpu.width, 4});

  Separator ramLine({ram.x, ram.y + 21, ram.width, 4});

  Label footer({0, 114, 240, 21}, "UI-06 Components");
  footer.setTextColor(theme::TextMuted);
  footer.setAlignment(TextAlign::Center);

  title.render(renderer);
  headerLine.render(renderer);

  cpuPanel.render(renderer);
  ramPanel.render(renderer);

  cpuTitle.render(renderer);
  cpuLine.render(renderer);
  cpuValue.render(renderer);

  ramTitle.render(renderer);
  ramLine.render(renderer);
  ramValue.render(renderer);

  footer.render(renderer);

  Separator vertical({118, 32, 4, 76}, Orientation::Vertical);

  vertical.setColor(theme::Accent);
  vertical.setThickness(2);
  vertical.render(renderer);

  renderer.endFrame();

  Serial.println("=== COMPONENT DIAGNOSTICS ===");

  Serial.printf("Label size: %u bytes\n", static_cast<unsigned>(sizeof(Label)));

  Serial.printf("Separator size: %u bytes\n",
                static_cast<unsigned>(sizeof(Separator)));

  Serial.printf("Panel size: %u bytes\n", static_cast<unsigned>(sizeof(Panel)));

  Serial.println("=============================");
}

void testComponentStates(ui::Renderer &renderer) {
  using namespace pocketops::ui;

  renderer.beginFrame();

  // Separator thickness: 1, 3, 5 px
  Separator thin({8, 4, 224, 10});

  Separator medium({8, 16, 224, 10});
  medium.setThickness(3);
  medium.setColor(theme::Accent);

  Separator thick({8, 28, 224, 10});
  thick.setThickness(5);
  thick.setColor(theme::Warning);

  thin.render(renderer);
  medium.render(renderer);
  thick.render(renderer);

  // Panel with border and padding
  Panel left({4, 44, 114, 64});
  left.setPadding(4);
  left.render(renderer);

  // Panel without border, increased padding
  Panel right({122, 44, 114, 64});
  right.setBorderVisible(false);
  right.setPadding(12);
  right.render(renderer);

  // Visualize content bounds
  renderer.drawRect(left.contentBounds(), theme::Accent);

  renderer.drawRect(right.contentBounds(), theme::Accent);

  // Hidden components
  Panel hiddenPanel({4, 112, 114, 20});
  hiddenPanel.setBackgroundColor(theme::Error);
  hiddenPanel.setVisible(false);
  hiddenPanel.render(renderer);

  Separator hiddenLine({122, 112, 114, 20});
  hiddenLine.setColor(theme::Error);
  hiddenLine.setThickness(5);
  hiddenLine.setVisible(false);
  hiddenLine.render(renderer);

  renderer.endFrame();

  const Rect a = left.contentBounds();
  const Rect b = right.contentBounds();

  Serial.println("=== COMPONENT STATE TEST ===");

  Serial.printf("Left content: x=%ld y=%ld w=%ld h=%ld\n",
                static_cast<long>(a.x), static_cast<long>(a.y),
                static_cast<long>(a.width), static_cast<long>(a.height));

  Serial.printf("Right content: x=%ld y=%ld w=%ld h=%ld\n",
                static_cast<long>(b.x), static_cast<long>(b.y),
                static_cast<long>(b.width), static_cast<long>(b.height));

  Serial.println("============================");
}

void testComponentMemory(ui::Renderer &renderer) {
  using namespace pocketops::ui;

  // Warm-up
  testComponents(renderer);

  const auto before = memoryDiag::capture();

  const uint32_t started = millis();

  for (uint32_t i = 0; i < 200; ++i) {
    renderer.beginFrame();

    Panel panel({4, 4, 232, 127});
    panel.render(renderer);

    Label label(panel.contentBounds(), "Memory test");

    label.setBackgroundColor(theme::Surface);
    label.setAlignment(TextAlign::Center);
    label.render(renderer);

    Separator line({8, 90, 224, 4});
    line.render(renderer);

    renderer.endFrame();

    delay(1);
  }

  const uint32_t elapsed = millis() - started;

  const auto after = memoryDiag::capture();

  Serial.println("=== COMPONENT MEMORY TEST ===");

  Serial.printf("Iterations: 200\n"
                "Elapsed: %lu ms\n"
                "Heap before: %lu bytes\n"
                "Heap after: %lu bytes\n"
                "Heap delta: %ld bytes\n"
                "Max alloc before: %lu bytes\n"
                "Max alloc after: %lu bytes\n",

                static_cast<unsigned long>(elapsed),
                static_cast<unsigned long>(before.freeHeap),
                static_cast<unsigned long>(after.freeHeap),

                static_cast<long>(after.freeHeap) -
                    static_cast<long>(before.freeHeap),

                static_cast<unsigned long>(before.maxAllocHeap),
                static_cast<unsigned long>(after.maxAllocHeap));

  Serial.println("=============================");
}

void testProgressBars(ui::Renderer &renderer) {
  using namespace pocketops::ui;

  renderer.beginFrame();

  Label title({0, 0, 240, 20}, "UI-06.5 ProgressBar");

  title.setTextColor(theme::Accent);
  title.setAlignment(TextAlign::Center);
  title.render(renderer);

  const uint8_t values[] = {0, 25, 50, 75, 100};

  for (uint8_t i = 0; i < 5; ++i) {
    const int32_t y = 24 + i * 18;

    ProgressBar bar({4, y, 108, 12});

    bar.setValue(values[i]);
    bar.render(renderer);

    char buffer[8];

    snprintf(buffer, sizeof(buffer), "%u%%",
             static_cast<unsigned>(bar.percentage()));

    Label label({116, y - 2, 44, 16}, buffer);

    label.setAlignment(TextAlign::Right);
    label.render(renderer);
  }

  ProgressBar verticalA({168, 24, 18, 84}, Orientation::Vertical);

  ProgressBar verticalB({192, 24, 18, 84}, Orientation::Vertical);

  ProgressBar verticalC({216, 24, 18, 84}, Orientation::Vertical);

  verticalA.setValue(25);

  verticalB.setValue(60);
  verticalB.setFillColor(theme::Warning);

  verticalC.setValue(100);
  verticalC.setFillColor(theme::Error);

  verticalA.render(renderer);
  verticalB.render(renderer);
  verticalC.render(renderer);

  Label footer({0, 115, 240, 20}, "ProgressBar test");

  footer.setTextColor(theme::TextMuted);
  footer.setAlignment(TextAlign::Center);
  footer.render(renderer);

  renderer.endFrame();

  Serial.println("=== PROGRESS BAR DIAGNOSTICS ===");

  Serial.printf("ProgressBar size: %u bytes\n",
                static_cast<unsigned>(sizeof(ProgressBar)));

  Serial.println("================================");
}

void testButtonLogic() {
  using namespace pocketops::ui;
  using namespace pocketops::input;
  using pocketops::hal::KeyAction;

  Button button({0, 0, 100, 24}, "Test");

  KeyEvent event{};
  event.key = Key::Enter;

  button.setFocused(true);

  // Press Enter
  event.action = KeyAction::Pressed;
  button.handleEvent(event);

  const bool pressed = button.state() == ButtonState::Pressed;

  // Lose focus while Enter is held
  button.setFocused(false);

  const bool cancelled = button.state() == ButtonState::Normal;

  // Restore focus
  button.setFocused(true);

  // Release Enter
  event.action = KeyAction::Released;

  const bool activated = button.handleEvent(event);

  Serial.println("=== BUTTON LOGIC TEST ===");

  Serial.printf("Pressed state: %s\n", pressed ? "PASS" : "FAIL");

  Serial.printf("Focus loss cancellation: %s\n", cancelled ? "PASS" : "FAIL");

  Serial.printf("No unwanted activation: %s\n", !activated ? "PASS" : "FAIL");

  Serial.println("=========================");
}

void testProgressBarLogic() {
  using namespace pocketops::ui;

  ProgressBar bar({0, 0, 100, 12});

  Serial.println("=== PROGRESS BAR LOGIC TEST ===");

  auto check = [](const char *name, bool passed) {
    Serial.printf("%s: %s\n", name, passed ? "PASS" : "FAIL");
  };

  bar.setValue(50);

  check("Default range", bar.percentage() == 50);

  bar.setValue(-10);

  check("Lower clamp", bar.value() == 0 && bar.percentage() == 0);

  bar.setValue(150);

  check("Upper clamp", bar.value() == 100 && bar.percentage() == 100);

  const bool validRange = bar.setRange(-40, 60);

  bar.setValue(20);

  check("Custom range", validRange && bar.percentage() == 60);

  check("Reversed range rejected", !bar.setRange(100, 0));

  check("Empty range rejected", !bar.setRange(50, 50));

  check("Previous range preserved",
        bar.minimum() == -40 && bar.maximum() == 60 && bar.value() == 20);

  bar.setRange(0, 10);

  check("Range change clamps value", bar.value() == 10);

  bar.setRange(0, 1000000000);
  bar.setValue(500000000);

  check("Large integer range", bar.percentage() == 50);

  bar.setRange(INT32_MIN, INT32_MAX);
  bar.setValue(0);

  check("Full int32 range", bar.percentage() == 50);

  Serial.println("===============================");
}

void testListLogic() {
  using namespace pocketops::ui;
  using namespace pocketops::input;
  using pocketops::hal::KeyAction;

  ListItem items[] = {ListItem("A"), ListItem("B"), ListItem("C"),
                      ListItem("D"), ListItem("E"), ListItem("F")};

  List list({0, 0, 100, 88}, 22);

  auto check = [](const char *name, bool passed) {
    Serial.printf("%s: %s\n", name, passed ? "PASS" : "FAIL");
  };

  Serial.println("=== LIST LOGIC TEST ===");

  list.setItems(items, 6);

  check("Initial selection", list.selectedIndex() == 0);

  check("Visible count", list.visibleCount() == 4);

  list.setSelectedIndex(3);

  check("Selection inside viewport", list.scrollOffset() == 0);

  list.moveDown();

  check("Scroll down", list.selectedIndex() == 4 && list.scrollOffset() == 1);

  list.moveDown();

  check("Last item visible",
        list.selectedIndex() == 5 && list.scrollOffset() == 2);

  list.moveDown();

  check("Wrap to first", list.selectedIndex() == 0 && list.scrollOffset() == 0);

  list.moveUp();

  check("Wrap to last", list.selectedIndex() == 5 && list.scrollOffset() == 2);

  list.setSelectedIndex(1);

  check("Scroll up", list.scrollOffset() == 1);

  items[2].setEnabled(false);

  list.moveDown();

  check("Skip disabled item", list.selectedIndex() == 3);

  check("Reject disabled selection", !list.setSelectedIndex(2));

  list.setWrapNavigation(false);
  list.setSelectedIndex(5);

  check("Stop at boundary", !list.moveDown() && list.selectedIndex() == 5);

  KeyEvent event{};
  event.key = Key::Enter;
  event.action = KeyAction::Pressed;

  list.handleEvent(event);

  event.action = KeyAction::Released;

  check("Enter activation", list.handleEvent(event) == ListEvent::Activated);

  event.action = KeyAction::Pressed;
  list.handleEvent(event);

  list.moveUp();

  event.action = KeyAction::Released;

  check("Selection change cancels activation",
        list.handleEvent(event) == ListEvent::None);

  event.action = KeyAction::Pressed;
  list.handleEvent(event);

  list.setFocused(false);
  list.setFocused(true);

  event.action = KeyAction::Released;

  check("Focus loss cancels activation",
        list.handleEvent(event) == ListEvent::None);

  for (auto &item : items) {
    item.setEnabled(false);
  }

  list.setItems(items, 6);

  check("All items disabled", list.selectedIndex() == List::NoSelection &&
                                  !list.moveDown() && !list.moveUp());

  list.setItems(nullptr, 0);

  check("Empty list", list.selectedItem() == nullptr &&
                          list.selectedIndex() == List::NoSelection &&
                          list.scrollOffset() == 0 && !list.moveDown());

  Serial.println("=======================");
}

void testScrollPanelLogic() {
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

  Serial.println("=== SCROLL PANEL LOGIC TEST ===");

  ScrollPanel panel({10, 20, 200, 100});

  const Rect viewport = panel.viewport();

  check(viewport.x == 15 && viewport.y == 25 && viewport.width == 190 &&
            viewport.height == 90,
        "Initial viewport");

  check(panel.contentHeight() == 0, "Initial content height");

  check(panel.scrollOffset() == 0, "Initial scroll offset");

  check(!panel.canScroll(), "Empty content cannot scroll");

  panel.setContentHeight(50);

  check(!panel.canScroll() && panel.maxScrollOffset() == 0,
        "Content fits viewport");

  panel.setContentHeight(90);

  check(!panel.canScroll(), "Exact viewport fit");

  panel.setContentHeight(250);

  check(panel.canScroll(), "Overflowing content");

  check(panel.maxScrollOffset() == 160, "Maximum scroll offset");

  check(panel.setScrollOffset(40) && panel.scrollOffset() == 40,
        "Set scroll offset");

  check(!panel.setScrollOffset(40), "Unchanged offset");

  check(panel.setScrollOffset(-100) && panel.scrollOffset() == 0,
        "Lower boundary clamp");

  check(panel.setScrollOffset(1000) && panel.scrollOffset() == 160,
        "Upper boundary clamp");

  check(!panel.scrollDown(), "Bottom boundary");

  check(panel.scrollToTop() && panel.scrollOffset() == 0, "Scroll to top");

  check(!panel.scrollUp(), "Top boundary");

  check(panel.scrollStep() == 16, "Default scroll step");

  check(panel.scrollDown() && panel.scrollOffset() == 16, "Scroll down");

  check(panel.scrollUp() && panel.scrollOffset() == 0, "Scroll up");

  panel.setScrollStep(25);

  check(panel.scrollDown() && panel.scrollOffset() == 25, "Custom scroll step");

  panel.setScrollStep(0);

  check(panel.scrollStep() == 1, "Invalid scroll step");

  check(panel.scrollToBottom() && panel.scrollOffset() == 160,
        "Scroll to bottom");

  panel.setContentHeight(120);

  check(panel.scrollOffset() == 30, "Content shrink clamps offset");

  panel.setBounds({10, 20, 200, 150});

  check(panel.scrollOffset() == 0 && !panel.canScroll(),
        "Viewport growth clamps offset");

  panel.setContentHeight(300);
  panel.scrollToBottom();

  panel.setPadding(0);

  check(panel.viewport().height == 148 && panel.scrollOffset() == 152,
        "Padding change clamps offset");

  panel.setBorderVisible(false);

  check(panel.viewport().height == 150 && panel.scrollOffset() == 150,
        "Border change clamps offset");

  panel.setContentHeight(-100);

  check(panel.contentHeight() == 0 && panel.scrollOffset() == 0,
        "Negative content height");

  panel.setContentHeight(300);
  panel.scrollToBottom();

  panel.setBounds({0, 0, 0, 0});

  check(panel.viewport().isEmpty() && panel.scrollOffset() == 0 &&
            !panel.canScroll(),
        "Empty viewport");

  panel.setBounds({0, 0, 200, 100});

  panel.setContentHeight(std::numeric_limits<int32_t>::max());

  panel.setScrollOffset(100);

  check(panel.scrollBy(std::numeric_limits<int32_t>::max()) &&
            panel.scrollOffset() == panel.maxScrollOffset(),
        "Large positive delta");

  check(panel.scrollBy(std::numeric_limits<int32_t>::min()) &&
            panel.scrollOffset() == 0,
        "Large negative delta");

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.printf("ScrollPanel size: %zu bytes\n", sizeof(ScrollPanel));

  Serial.println("===============================");
}

void testScrollPanelOverflow() {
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

  Serial.println("=== SCROLL PANEL OVERFLOW TEST ===");

  ScrollPanel panel({10, 20, 200, 100});

  check(panel.overflow() == Overflow::Auto, "Default overflow policy");

  check(panel.scrollbarWidth() == 4, "Default scrollbar width");

  check(!panel.hasOverflow() && !panel.isScrollbarVisible(), "Empty content");

  panel.setContentHeight(90);

  check(!panel.hasOverflow() && !panel.isScrollbarVisible(),
        "Exact viewport fit");

  panel.setContentHeight(250);

  check(panel.hasOverflow(), "Content overflow detected");

  check(panel.canScroll() && panel.isScrollbarVisible(),
        "Auto enables scrolling");

  check(panel.viewport().width == 184, "Auto reserves scrollbar space");

  const Rect scrollbar = panel.scrollbarBounds();

  check(scrollbar.x == 201 && scrollbar.y == 25 && scrollbar.width == 4 &&
            scrollbar.height == 90,
        "Scrollbar geometry");

  panel.setScrollOffset(100);

  panel.setOverflow(Overflow::Hidden);

  check(panel.hasOverflow(), "Hidden preserves overflow detection");

  check(!panel.canScroll() && panel.maxScrollOffset() == 0,
        "Hidden disables scrolling");

  check(panel.scrollOffset() == 0, "Hidden resets scroll offset");

  check(!panel.isScrollbarVisible() && panel.scrollbarBounds().isEmpty(),
        "Hidden removes scrollbar");

  check(panel.viewport().width == 190, "Hidden restores viewport width");

  check(!panel.scrollDown(), "Hidden rejects scroll operation");

  panel.setOverflow(Overflow::Scroll);

  check(panel.canScroll() && panel.isScrollbarVisible(),
        "Scroll with overflowing content");

  panel.setContentHeight(40);

  check(!panel.hasOverflow() && !panel.canScroll(), "Scroll without overflow");

  check(panel.isScrollbarVisible(), "Scroll always reserves scrollbar");

  check(panel.viewport().width == 184, "Scroll preserves viewport width");

  panel.setOverflow(Overflow::Auto);

  check(!panel.isScrollbarVisible() && panel.viewport().width == 190,
        "Auto removes unnecessary scrollbar");

  panel.setContentHeight(250);

  panel.setScrollbarWidth(8);

  check(panel.scrollbarWidth() == 8 && panel.viewport().width == 180,
        "Custom scrollbar width");

  check(panel.scrollbarBounds().width == 8 && panel.scrollbarBounds().x == 197,
        "Custom scrollbar geometry");

  panel.setScrollbarWidth(0);

  check(panel.scrollbarWidth() == 1, "Minimum scrollbar width");

  panel.setScrollbarWidth(100);

  check(panel.scrollbarWidth() == 16, "Maximum scrollbar width");

  panel.setBounds({0, 0, 20, 100});

  check(!panel.isScrollbarVisible() && panel.viewport().width == 10 &&
            panel.canScroll(),
        "Narrow viewport protection");

  panel.setBounds({0, 0, 0, 0});

  check(panel.viewport().isEmpty() && !panel.isScrollbarVisible() &&
            !panel.canScroll(),
        "Empty viewport protection");

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.printf("ScrollPanel size: %zu bytes\n", sizeof(ScrollPanel));

  Serial.println("==================================");
}

void testScrollPanelRendering(ui::Renderer &renderer) {
  using namespace ui;

  renderer.beginFrame();

  renderer.drawText({0, 0, 240, 20}, "UI-06.10 ScrollPanel", theme::Accent,
                    theme::Background, TextAlign::Center);

  ScrollPanel panel({4, 24, 232, 88});

  panel.setContentHeight(180);

  panel.setScrollOffset(32);

  const int32_t width = panel.viewport().width;

  Label title({0, 0, width, 22}, "System settings");

  title.setBackgroundColor(theme::Surface);

  Label brightness({0, 28, width, 22}, "Brightness");

  brightness.setBackgroundColor(theme::Surface);

  ProgressBar progress({0, 54, width, 12});

  progress.setValue(75);

  Separator separator({0, 74, width, 2});

  Button network({0, 84, width, 26}, "Network");

  network.setFocused(true);

  Button diagnostics({0, 118, width, 26}, "Diagnostics");

  Button power({0, 152, width, 26}, "Power");

  panel.render(renderer, [&](Renderer &r) {
    title.render(r);
    brightness.render(r);
    progress.render(r);
    separator.render(r);
    network.render(r);
    diagnostics.render(r);
    power.render(r);
  });

  renderer.drawText({0, 116, 240, 19}, "Offset: 32 px", theme::TextMuted,
                    theme::Background, TextAlign::Center);

  renderer.endFrame();

  Serial.println("=== SCROLL PANEL RENDERING ===");

  Serial.printf("ScrollPanel size: %zu bytes\n", sizeof(ScrollPanel));

  Serial.printf("Viewport: %ld x %ld\n",
                static_cast<long>(panel.viewport().width),
                static_cast<long>(panel.viewport().height));

  Serial.printf("Scroll offset: %ld / %ld\n",
                static_cast<long>(panel.scrollOffset()),
                static_cast<long>(panel.maxScrollOffset()));

  Serial.println("==============================");
}

void testScrollPanelScrollbar() {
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

  Serial.println("=== SCROLLBAR LOGIC TEST ===");

  ScrollPanel panel({10, 20, 200, 100});

  check(panel.scrollbarThumbBounds().isEmpty(), "Empty content thumb");

  panel.setContentHeight(180);

  const Rect track = panel.scrollbarBounds();

  check(track.height == 90, "Track height");

  check(panel.scrollbarThumbBounds().height == 45, "Proportional thumb height");

  check(panel.scrollbarThumbBounds().y == track.y, "Thumb at top");

  panel.setScrollOffset(45);

  check(panel.scrollbarThumbBounds().y == track.y + 22, "Thumb at middle");

  panel.scrollToBottom();

  check(panel.scrollbarThumbBounds().bottom() == track.bottom(),
        "Thumb at bottom");

  panel.setContentHeight(100000);

  check(panel.scrollbarThumbBounds().height == 4, "Minimum thumb height");

  panel.scrollToBottom();

  check(panel.scrollbarThumbBounds().bottom() == track.bottom(),
        "Minimum thumb reaches bottom");

  panel.setOverflow(Overflow::Hidden);

  check(panel.scrollbarThumbBounds().isEmpty(), "Hidden thumb");

  panel.setOverflow(Overflow::Scroll);

  panel.setContentHeight(40);

  check(equals(panel.scrollbarThumbBounds(), panel.scrollbarBounds()),
        "Full track without overflow");

  panel.setContentHeight(0);

  check(equals(panel.scrollbarThumbBounds(), panel.scrollbarBounds()),
        "Full track with empty content");

  panel.setContentHeight(100000);

  panel.setBounds({0, 0, 100, 12});

  check(panel.scrollbarThumbBounds().height == 2, "Tiny track protection");

  panel.setBounds({0, 0, 0, 0});

  check(panel.scrollbarThumbBounds().isEmpty(), "Empty viewport thumb");

  panel.setVisible(false);

  check(!panel.isVisible(), "Hide panel");

  panel.setVisible(true);

  check(panel.isVisible(), "Show panel");

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.println("============================");
}

void testScrollPanelRenderState(ui::Renderer &renderer) {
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

  Serial.println("=== SCROLL PANEL RENDER STATE ===");

  renderer.beginFrame();

  ScrollPanel panel({0, 0, 100, 80});

  panel.setContentHeight(200);
  panel.setScrollOffset(20);

  bool called = false;

  renderer.pushTranslation(10, 10);
  renderer.pushClip({0, 0, 120, 100});

  const Rect parentClip = renderer.currentClip();

  panel.render(renderer, [&](Renderer &r) {
    called = true;

    const Point offset = r.currentTranslation();

    check(offset.x == 15 && offset.y == -5, "Content translation");

    check(r.translationDepth() == 2 && r.clipDepth() == 2,
          "Nested render state");
  });

  check(called, "Content callback invoked");

  check(renderer.translationDepth() == 1, "Parent translation depth restored");

  check(renderer.clipDepth() == 1, "Parent clip depth restored");

  const Point offset = renderer.currentTranslation();

  check(offset.x == 10 && offset.y == 10, "Parent translation restored");

  const Rect clip = renderer.currentClip();

  check(clip.x == parentClip.x && clip.y == parentClip.y &&
            clip.width == parentClip.width && clip.height == parentClip.height,
        "Parent clip restored");

  renderer.popClip();
  renderer.popTranslation();

  panel.setVisible(false);

  called = false;

  panel.render(renderer, [&](Renderer &) { called = true; });

  check(!called, "Hidden panel skips content");

  panel.setVisible(true);

  panel.setBounds({0, 0, 0, 0});

  called = false;

  panel.render(renderer, [&](Renderer &) { called = true; });

  check(!called, "Empty panel skips content");

  panel.setBounds({0, 0, 100, 80});

  for (std::size_t i = 0; i < Renderer::MaxClipDepth; ++i) {
    renderer.pushClip(renderer.bounds());
  }

  called = false;

  panel.render(renderer, [&](Renderer &) { called = true; });

  check(!called, "Clip overflow skips content");

  check(renderer.clipDepth() == Renderer::MaxClipDepth,
        "Clip overflow preserves depth");

  renderer.beginFrame();

  for (std::size_t i = 0; i < Renderer::MaxTranslationDepth; ++i) {
    renderer.pushTranslation(0, 0);
  }

  called = false;

  panel.render(renderer, [&](Renderer &) { called = true; });

  check(!called, "Translation overflow skips content");

  check(renderer.clipDepth() == 0, "Translation overflow restores clip");

  check(renderer.translationDepth() == Renderer::MaxTranslationDepth,
        "Translation overflow preserves depth");

  renderer.endFrame();

  Serial.printf("Passed: %u\n", passed);
  Serial.printf("Failed: %u\n", failed);

  Serial.println("=================================");
}
} // namespace pocketops::development::components
