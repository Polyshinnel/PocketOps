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
#include "core/System.h"
#include "core/Application.h"
#include "diagnostics/MemoryDiagnostics.h"
#include "diagnostics/InputDiagnostics.h"
#include "diagnostics/PowerDiagnostics.h"
#include "diagnostics/RenderDiagnostics.h"
#include "development/GraphicsTests.h"
#include "development/ComponentTests.h"

pocketops::core::Application application;

auto& systemCore = application.system();

auto& display = systemCore.display();
auto& canvas = systemCore.canvas();
auto& power = systemCore.power();
auto& speaker = systemCore.speaker();
auto& input = systemCore.input();

auto& renderer = application.renderer();


namespace color = pocketops::hal::color;
namespace theme = pocketops::ui::theme;
namespace memoryDiag = pocketops::diagnostics::memory;
namespace inputDiag = pocketops::diagnostics::input;
namespace powerDiag = pocketops::diagnostics::power;
namespace rendererDiag = pocketops::diagnostics::renderer;
namespace graphicsTests = pocketops::development::graphics;
namespace componentTests = pocketops::development::components;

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

void renderPowerInfo()
{
    using namespace pocketops::ui;

    const auto snapshot = powerDiag::capture(power);

    powerDiag::print(snapshot);

    renderer.beginFrame();

    Label title(
        {0, 0, 240, 22},
        "Система питания"
    );

    title.setTextColor(theme::Accent);
    title.setAlignment(TextAlign::Center);
    title.render(renderer);

    Separator header({4, 22, 232, 2});
    header.render(renderer);

    Panel panel({4, 28, 232, 78});
    panel.render(renderer);

    Label levelTitle({12, 30, 120, 20}, "Заряд");

    levelTitle.setBackgroundColor(theme::Surface);
    levelTitle.render(renderer);

    char levelBuffer[16];

    if (snapshot.isLevelValid()) {
        snprintf(
            levelBuffer,
            sizeof(levelBuffer),
            "%ld%%",
            static_cast<long>(snapshot.level)
        );
    } else {
        snprintf(
            levelBuffer,
            sizeof(levelBuffer),
            "N/A"
        );
    }

    Label levelValue(
        {136, 30, 92, 20},
        levelBuffer
    );

    levelValue.setAlignment(TextAlign::Right);
    levelValue.setBackgroundColor(theme::Surface);

    levelValue.setTextColor(
        snapshot.isLevelValid()
            ? theme::Accent
            : theme::TextMuted
    );

    levelValue.render(renderer);

    ProgressBar battery({12, 52, 216, 16});

    battery.setBackgroundColor(theme::Background);

    if (snapshot.isLevelValid()) {
        battery.setValue(snapshot.level);

        if (snapshot.level <= 15) {
            battery.setFillColor(theme::Error);
        } else if (snapshot.level <= 30) {
            battery.setFillColor(theme::Warning);
        }
    }

    battery.render(renderer);

    Label voltageTitle(
        {12, 76, 126, 24},
        "Напряжение"
    );

    voltageTitle.setTextColor(theme::TextMuted);
    voltageTitle.setBackgroundColor(theme::Surface);
    voltageTitle.render(renderer);

    char voltageBuffer[24];

    if (snapshot.isVoltageValid()) {
        snprintf(
            voltageBuffer,
            sizeof(voltageBuffer),
            "%ld мВ",
            static_cast<long>(snapshot.voltageMv)
        );
    } else {
        snprintf(
            voltageBuffer,
            sizeof(voltageBuffer),
            "N/A"
        );
    }

    Label voltageValue(
        {138, 76, 90, 24},
        voltageBuffer
    );

    voltageValue.setAlignment(TextAlign::Right);
    voltageValue.setBackgroundColor(theme::Surface);
    voltageValue.render(renderer);

    Separator footerLine({4, 114, 232, 2});
    footerLine.render(renderer);

    Label footer(
        {0, 116, 240, 19},
        "Enter Refresh"
    );

    footer.setTextColor(theme::TextMuted);
    footer.setAlignment(TextAlign::Center);
    footer.render(renderer);

    renderer.endFrame();
}

void setup()
{
    if (!application.begin()) {
        return;
    }

    renderPowerInfo();

    memoryDiag::print();
}



void loop()
{
    using namespace pocketops::input;
    using pocketops::hal::KeyAction;

    if (!application.isReady()) {
        delay(100);
        return;
    }

    application.update();

    KeyEvent event{};


    while (input.pollEvent(event)) {
        inputDiag::print(event);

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

                    componentTests::testProgressBars(renderer);
                    componentTests::testProgressBarLogic();
                    memoryDiag::print();

                    continue;

                case Key::F7:
                    buttons[focusedButton].setFocused(false);
                    buttonTestActive = false;
                    menuList.setFocused(false);
                    listTestActive = false;

                    componentTests::testComponentMemory(renderer);
                    continue;

                case Key::F8:
                    componentTests::testButtonLogic();
                    	componentTests::testListLogic();
                    rendererDiag::print(renderer);
                    memoryDiag::print();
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
                    if (systemCore.isSpeakerAvailable()) {
                        speaker.tone(1000, 5000);
                    }
                    continue;

                case Key::F12:
                    if (systemCore.isSpeakerAvailable()) {
                        speaker.stop();
                    }
                    continue;

                default:
                    break;
            }
        }

        if (
            event.key == Key::Character &&
            event.action == KeyAction::Pressed &&
            event.modifiers == modifier::None
        ) {
            switch (event.character) {
                case U'1':
                    graphicsTests::testRenderer(renderer);
                    continue;

                case U'2':
                    graphicsTests::testLabel(renderer);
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

                componentTests::testComponents(renderer);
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
                componentTests::testComponents(renderer);
            } else {
                handleButtonTestEvent(event);
            }

            continue;
        }

    }

    delay(1);
}
