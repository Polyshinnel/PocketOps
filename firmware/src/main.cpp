#include <Arduino.h>

#include "hal/Hardware.h"
#include "hal/Display.h"
#include "hal/Color.h"
#include "input/InputManager.h"
#include "hal/Power.h"
#include "hal/Speaker.h"
#include "fonts/PocketOpsMono.h"
#include "hal/Canvas.h"
#include "ui/theme/Theme.h"
#include "ui/Renderer.h"
#include "ui/components/Label.h"
#include "ui/components/Separator.h"
#include "ui/components/Panel.h"
#include "ui/components/Button.h"
#include "ui/components/ProgressBar.h"
#include "ui/components/ListItem.h"
#include "ui/components/List.h"

pocketops::hal::Hardware hardware;
pocketops::hal::Display display;
pocketops::hal::Canvas canvas;
pocketops::ui::Renderer renderer(canvas);
pocketops::hal::Power power;
pocketops::hal::Speaker speaker;
pocketops::input::InputManager input;


namespace color = pocketops::hal::color;
namespace theme = pocketops::ui::theme;
bool systemReady = false;

pocketops::ui::Button buttons[] = {
    pocketops::ui::Button({4, 28, 232, 24}, "Настройки"),
    pocketops::ui::Button({4, 56, 232, 24}, "Диагностика"),
    pocketops::ui::Button({4, 84, 232, 24}, "Недоступно")
};

pocketops::ui::ListItem menuItems[] = {
    pocketops::ui::ListItem("Серверы", ">"),
    pocketops::ui::ListItem("Контейнеры", ">"),
    pocketops::ui::ListItem("Развёртывания", ">"),
    pocketops::ui::ListItem("Мониторинг", ">"),
    pocketops::ui::ListItem("Сеть", ">"),
    pocketops::ui::ListItem("Диагностика", ">"),
    pocketops::ui::ListItem("Файлы", ">"),
    pocketops::ui::ListItem("Терминал", ">"),
    pocketops::ui::ListItem("Обновления", ">"),
    pocketops::ui::ListItem("Настройки", ">")
};

pocketops::ui::List menuList(
    {4, 26, 232, 88},
    22
);

bool listTestActive = false;

uint8_t focusedButton = 0;
uint32_t buttonActivations = 0;

bool buttonTestActive = false;

void renderButtonTest()
{
    using namespace pocketops::ui;

    renderer.beginFrame();

    Label title(
        {0, 0, 240, 24},
        "UI-06.4 Button"
    );

    title.setAlignment(TextAlign::Center);
    title.setTextColor(theme::Accent);
    title.render(renderer);

    for (const auto& button : buttons) {
        button.render(renderer);
    }

    char buffer[32];

    snprintf(
        buffer,
        sizeof(buffer),
        "Activations: %lu",
        static_cast<unsigned long>(
            buttonActivations
        )
    );

    Label footer({0, 112, 240, 23}, buffer);

    footer.setTextColor(theme::TextMuted);
    footer.setAlignment(TextAlign::Center);
    footer.render(renderer);

    renderer.endFrame();
}

void startButtonTest()
{
    focusedButton = 0;
    buttonActivations = 0;

    for (auto& button : buttons) {
        button.setFocused(false);
    }

    buttons[0].setEnabled(true);
    buttons[1].setEnabled(true);
    buttons[2].setEnabled(false);

    buttons[0].setFocused(true);

    buttonTestActive = true;

    renderButtonTest();

    Serial.printf(
        "Button object size: %u bytes\n",
        static_cast<unsigned>(
            sizeof(pocketops::ui::Button)
        )
    );
}

void handleButtonTestEvent(
    const pocketops::input::KeyEvent& event
)
{
    using namespace pocketops::ui;
    using namespace pocketops::input;
    using pocketops::hal::KeyAction;

    if (event.action == KeyAction::Pressed ||
        event.action == KeyAction::Repeat) {

        if (event.key == Key::Up ||
            event.key == Key::Down) {

            buttons[focusedButton].setFocused(false);

            if (event.key == Key::Up) {
                focusedButton =
                    (focusedButton + 2) % 3;
            } else {
                focusedButton =
                    (focusedButton + 1) % 3;
            }

            buttons[focusedButton].setFocused(true);

            renderButtonTest();
            return;
        }
    }

    auto& button = buttons[focusedButton];

    const ButtonState previous = button.state();

    const bool activated = button.handleEvent(event);

    if (activated) {
        ++buttonActivations;

        Serial.printf(
            "[BUTTON] Activated: %s\n",
            button.text()
        );
    }

    if (activated || previous != button.state()) {
        renderButtonTest();
    }
}

void printMemoryInfo() {
    Serial.println("=== MEMORY DIAGNOSTICS ===");

    Serial.printf(
        "Heap size: %lu bytes\n",
        static_cast<unsigned long>(ESP.getHeapSize())
    );

    Serial.printf(
        "Free heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getFreeHeap())
    );

    Serial.printf(
        "Min free heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getMinFreeHeap())
    );

    Serial.printf(
        "Max alloc heap: %lu bytes\n",
        static_cast<unsigned long>(ESP.getMaxAllocHeap())
    );

    Serial.printf(
        "PSRAM size: %lu bytes\n",
        static_cast<unsigned long>(ESP.getPsramSize())
    );

    Serial.printf(
        "Free PSRAM: %lu bytes\n",
        static_cast<unsigned long>(ESP.getFreePsram())
    );

    Serial.println("==========================");
}


void testRenderer() {
    using namespace pocketops::ui;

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

void printRendererInfo() {
    const auto latin = renderer.measureText("PocketOps");
    const auto cyrillic = renderer.measureText("Привет");
    const auto ascii = renderer.measureText("Hello!");

    Serial.println("=== RENDERER DIAGNOSTICS ===");

    Serial.printf(
        "Font height: %ld px\n",
        static_cast<long>(latin.height)
    );

    Serial.printf(
        "PocketOps: %ld px\n",
        static_cast<long>(latin.width)
    );

    Serial.printf(
        "Cyrillic (6 chars): %ld px\n",
        static_cast<long>(cyrillic.width)
    );

    Serial.printf(
        "ASCII (6 chars): %ld px\n",
        static_cast<long>(ascii.width)
    );

    Serial.println("============================");
}

void testLabel()
{
    using namespace pocketops::ui;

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

void testComponents()
{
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

    Label cpuTitle(
        {cpu.x, cpu.y, cpu.width, 20},
        "CPU"
    );

    Label cpuValue(
        {cpu.x, cpu.y + 26, cpu.width, 24},
        "240 MHz"
    );

    Label ramTitle(
        {ram.x, ram.y, ram.width, 20},
        "RAM"
    );

    char ramBuffer[24];

    snprintf(
        ramBuffer,
        sizeof(ramBuffer),
        "%lu KB",
        static_cast<unsigned long>(
            ESP.getFreeHeap() / 1024
        )
    );

    Label ramValue(
        {ram.x, ram.y + 26, ram.width, 24},
        ramBuffer
    );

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

    Separator cpuLine(
        {cpu.x, cpu.y + 21, cpu.width, 4}
    );

    Separator ramLine(
        {ram.x, ram.y + 21, ram.width, 4}
    );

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

    Separator vertical(
        {118, 32, 4, 76},
        Orientation::Vertical
    );

    vertical.setColor(theme::Accent);
    vertical.setThickness(2);
    vertical.render(renderer);

    renderer.endFrame();

    Serial.println("=== COMPONENT DIAGNOSTICS ===");

    Serial.printf(
        "Label size: %u bytes\n",
        static_cast<unsigned>(sizeof(Label))
    );

    Serial.printf(
        "Separator size: %u bytes\n",
        static_cast<unsigned>(sizeof(Separator))
    );

    Serial.printf(
        "Panel size: %u bytes\n",
        static_cast<unsigned>(sizeof(Panel))
    );

    Serial.println("=============================");
}

void testComponentStates()
{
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
    renderer.drawRect(
        left.contentBounds(),
        theme::Accent
    );

    renderer.drawRect(
        right.contentBounds(),
        theme::Accent
    );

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

    Serial.printf(
        "Left content: x=%ld y=%ld w=%ld h=%ld\n",
        static_cast<long>(a.x),
        static_cast<long>(a.y),
        static_cast<long>(a.width),
        static_cast<long>(a.height)
    );

    Serial.printf(
        "Right content: x=%ld y=%ld w=%ld h=%ld\n",
        static_cast<long>(b.x),
        static_cast<long>(b.y),
        static_cast<long>(b.width),
        static_cast<long>(b.height)
    );

    Serial.println("============================");
}

void testButtonLogic()
{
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

    const bool pressed =
        button.state() == ButtonState::Pressed;

    // Lose focus while Enter is held
    button.setFocused(false);

    const bool cancelled =
        button.state() == ButtonState::Normal;

    // Restore focus
    button.setFocused(true);

    // Release Enter
    event.action = KeyAction::Released;

    const bool activated = button.handleEvent(event);

    Serial.println("=== BUTTON LOGIC TEST ===");

    Serial.printf(
        "Pressed state: %s\n",
        pressed ? "PASS" : "FAIL"
    );

    Serial.printf(
        "Focus loss cancellation: %s\n",
        cancelled ? "PASS" : "FAIL"
    );

    Serial.printf(
        "No unwanted activation: %s\n",
        !activated ? "PASS" : "FAIL"
    );

    Serial.println("=========================");
}

void testProgressBars()
{
    using namespace pocketops::ui;

    renderer.beginFrame();

    Label title(
        {0, 0, 240, 20},
        "UI-06.5 ProgressBar"
    );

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

        snprintf(
            buffer,
            sizeof(buffer),
            "%u%%",
            static_cast<unsigned>(bar.percentage())
        );

        Label label({116, y - 2, 44, 16}, buffer);

        label.setAlignment(TextAlign::Right);
        label.render(renderer);
    }

    ProgressBar verticalA(
        {168, 24, 18, 84},
        Orientation::Vertical
    );

    ProgressBar verticalB(
        {192, 24, 18, 84},
        Orientation::Vertical
    );

    ProgressBar verticalC(
        {216, 24, 18, 84},
        Orientation::Vertical
    );

    verticalA.setValue(25);

    verticalB.setValue(60);
    verticalB.setFillColor(theme::Warning);

    verticalC.setValue(100);
    verticalC.setFillColor(theme::Error);

    verticalA.render(renderer);
    verticalB.render(renderer);
    verticalC.render(renderer);

    Label footer(
        {0, 115, 240, 20},
        "ProgressBar test"
    );

    footer.setTextColor(theme::TextMuted);
    footer.setAlignment(TextAlign::Center);
    footer.render(renderer);

    renderer.endFrame();

    Serial.println("=== PROGRESS BAR DIAGNOSTICS ===");

    Serial.printf(
        "ProgressBar size: %u bytes\n",
        static_cast<unsigned>(sizeof(ProgressBar))
    );

    Serial.println("================================");
}


void testProgressBarLogic()
{
    using namespace pocketops::ui;

    ProgressBar bar({0, 0, 100, 12});

    Serial.println("=== PROGRESS BAR LOGIC TEST ===");

    auto check = [](const char* name, bool passed) {
        Serial.printf(
            "%s: %s\n",
            name,
            passed ? "PASS" : "FAIL"
        );
    };

    bar.setValue(50);

    check(
        "Default range",
        bar.percentage() == 50
    );

    bar.setValue(-10);

    check(
        "Lower clamp",
        bar.value() == 0 &&
        bar.percentage() == 0
    );

    bar.setValue(150);

    check(
        "Upper clamp",
        bar.value() == 100 &&
        bar.percentage() == 100
    );

    const bool validRange = bar.setRange(-40, 60);

    bar.setValue(20);

    check(
        "Custom range",
        validRange && bar.percentage() == 60
    );

    check(
        "Reversed range rejected",
        !bar.setRange(100, 0)
    );

    check(
        "Empty range rejected",
        !bar.setRange(50, 50)
    );

    check(
        "Previous range preserved",
        bar.minimum() == -40 &&
        bar.maximum() == 60 &&
        bar.value() == 20
    );

    bar.setRange(0, 10);

    check(
        "Range change clamps value",
        bar.value() == 10
    );

    bar.setRange(0, 1000000000);
    bar.setValue(500000000);

    check(
        "Large integer range",
        bar.percentage() == 50
    );

    bar.setRange(INT32_MIN, INT32_MAX);
    bar.setValue(0);

    check(
        "Full int32 range",
        bar.percentage() == 50
    );

    Serial.println("===============================");
}

void renderListTest()
{
    using namespace pocketops::ui;

    renderer.beginFrame();

    Label title(
        {4, 0, 232, 22},
        "PocketOps"
    );

    title.setTextColor(theme::Accent);
    title.render(renderer);

    Separator header({4, 22, 232, 2});
    header.render(renderer);

    menuList.render(renderer);

    Separator footerLine({4, 115, 232, 2});
    footerLine.render(renderer);

    Label navigation(
        {4, 117, 140, 18},
        "↑↓ Navigate"
    );

    navigation.setTextColor(theme::TextMuted);
    navigation.render(renderer);

    char buffer[24];

    snprintf(
        buffer,
        sizeof(buffer),
        "%ld/%ld",
        static_cast<long>(
            menuList.selectedIndex() + 1
        ),
        static_cast<long>(menuList.count())
    );

    Label position(
        {150, 117, 86, 18},
        buffer
    );

    position.setAlignment(TextAlign::Right);
    position.setTextColor(theme::TextMuted);
    position.render(renderer);

    renderer.endFrame();
}

void startListTest()
{
    using namespace pocketops::ui;

    buttons[focusedButton].setFocused(false);
    buttonTestActive = false;

    // Disable OTA menu item for testing
    menuItems[8].setEnabled(false);

    menuList.setItems(
        menuItems,
        sizeof(menuItems) / sizeof(menuItems[0])
    );

    menuList.setFocused(true);

    listTestActive = true;

    renderListTest();

    Serial.println("=== LIST DIAGNOSTICS ===");

    Serial.printf(
        "ListItem size: %u bytes\n",
        static_cast<unsigned>(sizeof(ListItem))
    );

    Serial.printf(
        "List size: %u bytes\n",
        static_cast<unsigned>(sizeof(List))
    );

    Serial.printf(
        "Visible items: %ld\n",
        static_cast<long>(menuList.visibleCount())
    );

    Serial.println("========================");
}

void handleListTestEvent(
    const pocketops::input::KeyEvent& event
)
{
    using namespace pocketops::ui;

    const ListEvent result =
        menuList.handleEvent(event);

    switch (result) {
        case ListEvent::SelectionChanged:
            Serial.printf(
                "[LIST] Selected: %ld Offset: %ld\n",
                static_cast<long>(
                    menuList.selectedIndex()
                ),
                static_cast<long>(
                    menuList.scrollOffset()
                )
            );

            renderListTest();
            break;

        case ListEvent::Activated: {
            const auto* item =
                menuList.selectedItem();

            if (item) {
                Serial.printf(
                    "[LIST] Activated: %s\n",
                    item->text()
                );
            }

            break;
        }

        case ListEvent::None:
            break;
    }
}

void setup() {
    hardware.begin();

    Serial.begin(115200);
    delay(1000);

    Serial.println("=== POCKETOPS BOOT ===");

    if (speaker.begin()) {
        Serial.println("[OK] Speaker initialized");
    } else {
        Serial.println("[WARN] Speaker initialization failed");
    }

    if (!display.begin()) {
        Serial.println("[ERROR] Display initialization failed");
        return;
    }

    Serial.println("[OK] Display initialized");

    if (!canvas.begin(display.width(), display.height())) {
        Serial.println("[ERROR] Canvas initialization failed");
        return;
    }

    Serial.printf(
        "[OK] Canvas initialized: %lu bytes\n",
        static_cast<unsigned long>(canvas.bufferSize())
    );

    Serial.println("[INFO] Starting renderer test");

    startListTest();
    printMemoryInfo();

    systemReady = true;

    Serial.println("[OK] System ready");
}

void printKeyEvent(
    const pocketops::input::KeyEvent& event
) {
    Serial.printf(
        "[%lu ms] ID=%u Key=%u Action=%u Char=U+%04lX Mod=0x%02X\n",
        static_cast<unsigned long>(event.timestamp),
        static_cast<unsigned>(event.physicalId),
        static_cast<unsigned>(event.key),
        static_cast<unsigned>(event.action),
        static_cast<unsigned long>(event.character),
        static_cast<unsigned>(event.modifiers)
    );
}


void printPowerInfo() {
    const int32_t level = power.batteryLevel();
    const int32_t voltage = power.batteryVoltageMv();

    Serial.println("=== POWER DIAGNOSTICS ===");

    Serial.printf(
        "Battery level: %ld %%\n",
        static_cast<long>(level)
    );

    Serial.printf(
        "Battery voltage: %ld mV\n",
        static_cast<long>(voltage)
    );

    Serial.println("=========================");

    char buffer[48];

    display.clear(color::Black);
    display.setCursor(0, 0);

    display.setTextColor(color::Green);
    display.println("PocketOps v0.0.1");

    display.setTextColor(color::White);
    display.println("Система питания");
    display.println("");

    if (voltage > 0 && level >= 0 && level <= 100) {
        snprintf(
            buffer,
            sizeof(buffer),
            "Заряд: %ld%%",
            static_cast<long>(level)
        );

        display.println(buffer);
    } else {
        display.println("Заряд: N/A");
    }

    if (voltage > 0) {
        snprintf(
            buffer,
            sizeof(buffer),
            "Напряжение: %ld мВ",
            static_cast<long>(voltage)
        );

        display.println(buffer);
    } else {
        display.println("Напряжение: N/A");
    }
}


void testComponentMemory()
{
    using namespace pocketops::ui;

    // Warm-up
    testComponents();

    const uint32_t heapBefore = ESP.getFreeHeap();
    const uint32_t maxBefore = ESP.getMaxAllocHeap();

    const uint32_t started = millis();

    for (uint32_t i = 0; i < 200; ++i) {
        renderer.beginFrame();

        Panel panel({4, 4, 232, 127});
        panel.render(renderer);

        Label label(
            panel.contentBounds(),
            "Memory test"
        );

        label.setBackgroundColor(theme::Surface);
        label.setAlignment(TextAlign::Center);
        label.render(renderer);

        Separator line({8, 90, 224, 4});
        line.render(renderer);

        renderer.endFrame();

        delay(1);
    }

    const uint32_t elapsed = millis() - started;

    const uint32_t heapAfter = ESP.getFreeHeap();
    const uint32_t maxAfter = ESP.getMaxAllocHeap();

    Serial.println("=== COMPONENT MEMORY TEST ===");

    Serial.printf(
        "Iterations: 200\n"
        "Elapsed: %lu ms\n"
        "Heap before: %lu bytes\n"
        "Heap after: %lu bytes\n"
        "Heap delta: %ld bytes\n"
        "Max alloc before: %lu bytes\n"
        "Max alloc after: %lu bytes\n",
        static_cast<unsigned long>(elapsed),
        static_cast<unsigned long>(heapBefore),
        static_cast<unsigned long>(heapAfter),
        static_cast<long>(heapAfter) -
            static_cast<long>(heapBefore),
        static_cast<unsigned long>(maxBefore),
        static_cast<unsigned long>(maxAfter)
    );

    Serial.println("=============================");
}


void testListLogic()
{
    using namespace pocketops::ui;
    using namespace pocketops::input;
    using pocketops::hal::KeyAction;

    ListItem items[] = {
        ListItem("A"),
        ListItem("B"),
        ListItem("C"),
        ListItem("D"),
        ListItem("E"),
        ListItem("F")
    };

    List list({0, 0, 100, 88}, 22);

    auto check = [](const char* name, bool passed) {
        Serial.printf(
            "%s: %s\n",
            name,
            passed ? "PASS" : "FAIL"
        );
    };

    Serial.println("=== LIST LOGIC TEST ===");

    list.setItems(items, 6);

    check(
        "Initial selection",
        list.selectedIndex() == 0
    );

    check(
        "Visible count",
        list.visibleCount() == 4
    );

    list.setSelectedIndex(3);

    check(
        "Selection inside viewport",
        list.scrollOffset() == 0
    );

    list.moveDown();

    check(
        "Scroll down",
        list.selectedIndex() == 4 &&
        list.scrollOffset() == 1
    );

    list.moveDown();

    check(
        "Last item visible",
        list.selectedIndex() == 5 &&
        list.scrollOffset() == 2
    );

    list.moveDown();

    check(
        "Wrap to first",
        list.selectedIndex() == 0 &&
        list.scrollOffset() == 0
    );

    list.moveUp();

    check(
        "Wrap to last",
        list.selectedIndex() == 5 &&
        list.scrollOffset() == 2
    );

    list.setSelectedIndex(1);

    check(
        "Scroll up",
        list.scrollOffset() == 1
    );

    items[2].setEnabled(false);

    list.moveDown();

    check(
        "Skip disabled item",
        list.selectedIndex() == 3
    );

    check(
        "Reject disabled selection",
        !list.setSelectedIndex(2)
    );

    list.setWrapNavigation(false);
    list.setSelectedIndex(5);

    check(
        "Stop at boundary",
        !list.moveDown() &&
        list.selectedIndex() == 5
    );

    KeyEvent event{};
    event.key = Key::Enter;
    event.action = KeyAction::Pressed;

    list.handleEvent(event);

    event.action = KeyAction::Released;

    check(
        "Enter activation",
        list.handleEvent(event) ==
            ListEvent::Activated
    );

    event.action = KeyAction::Pressed;
    list.handleEvent(event);

    list.moveUp();

    event.action = KeyAction::Released;

    check(
        "Selection change cancels activation",
        list.handleEvent(event) ==
            ListEvent::None
    );

    event.action = KeyAction::Pressed;
    list.handleEvent(event);

    list.setFocused(false);
    list.setFocused(true);

    event.action = KeyAction::Released;

    check(
        "Focus loss cancels activation",
        list.handleEvent(event) ==
            ListEvent::None
    );

    for (auto& item : items) {
        item.setEnabled(false);
    }

    list.setItems(items, 6);

    check(
        "All items disabled",
        list.selectedIndex() == List::NoSelection &&
        !list.moveDown() &&
        !list.moveUp()
    );

    list.setItems(nullptr, 0);

    check(
        "Empty list",
        list.selectedItem() == nullptr &&
        list.selectedIndex() == List::NoSelection &&
        list.scrollOffset() == 0 &&
        !list.moveDown()
    );

    Serial.println("=======================");
}


void loop()
{
    using pocketops::input::Key;
    using pocketops::hal::KeyAction;

    if (!systemReady) {
        delay(1000);
        return;
    }

    hardware.update();
    input.update();

    pocketops::input::KeyEvent event;

    while (input.pollEvent(event)) {
        printKeyEvent(event);

        // Global system shortcuts
        if (event.action == KeyAction::Pressed) {
            switch (event.key) {
                case Key::F1:
                    display.setBrightness(32);
                    continue;

                case Key::F2:
                    display.setBrightness(128);
                    continue;

                case Key::F3:
                    display.setBrightness(255);
                    continue;

                case Key::F4:
                    display.sleep();
                    continue;

                case Key::F5:
                    display.wakeup();
                    continue;

                case Key::F6:
                    buttons[focusedButton].setFocused(false);
                    buttonTestActive = false;
                    menuList.setFocused(false);
                    listTestActive = false;

                    testProgressBars();
                    testProgressBarLogic();
                    printMemoryInfo();

                    continue;

                case Key::F7:
                    buttons[focusedButton].setFocused(false);
                    buttonTestActive = false;
                    menuList.setFocused(false);
                    listTestActive = false;

                    testComponentMemory();
                    continue;

                case Key::F8:
                    testButtonLogic();
                    testListLogic();
                    printMemoryInfo();
                    continue;

                case Key::F9:
                    menuList.setFocused(false);
                    listTestActive = false;
                    startButtonTest();
                    continue;

                case Key::F10:
                    startListTest();
                    continue;
                    
                case Key::F11:
                    speaker.tone(1000, 5000);
                    continue;

                case Key::F12:
                    speaker.stop();
                    continue;

                default:
                    break;
            }
        }

        if (listTestActive) {
            if (
                event.key == Key::Escape &&
                event.action == KeyAction::Pressed
            ) {
                menuList.setFocused(false);
                listTestActive = false;

                testComponents();
            } else {
                handleListTestEvent(event);
            }

            continue;
        }

        // Active screen events
        if (buttonTestActive) {
            if (
                event.key == Key::Escape &&
                event.action == KeyAction::Pressed
            ) {
                buttons[focusedButton].setFocused(false);
                buttonTestActive = false;
                testComponents();
            } else {
                handleButtonTestEvent(event);
            }

            continue;
        }

        // Legacy diagnostics
        if (
            event.key == Key::Enter &&
            event.action == KeyAction::Pressed
        ) {
            printPowerInfo();
        }
    }

    delay(1);
}