#include <Arduino.h>
#include <M5Cardputer.h>

void setup()
{
    auto cfg = M5.config();
    M5Cardputer.begin(cfg, true);

    Serial.begin(115200);

    M5Cardputer.Display.setRotation(0);
    M5Cardputer.Display.fillScreen(TFT_BLACK);
    M5Cardputer.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5Cardputer.Display.setTextSize(2);
    M5Cardputer.Display.setCursor(8, 8);

    M5Cardputer.Display.println("PocketOps v0.0.1");
    M5Cardputer.Display.println("----------------");

    M5Cardputer.Display.setTextSize(1);

    M5Cardputer.Display.printf(
        "CPU: %s\n", ESP.getChipModel()
    );

    M5Cardputer.Display.printf(
        "Clock: %u MHz\n", ESP.getCpuFreqMHz()
    );

    M5Cardputer.Display.printf(
        "Flash: %u MB\n",
        ESP.getFlashChipSize() / 1024 / 1024
    );

    M5Cardputer.Display.printf(
        "Free heap: %u KB\n",
        ESP.getFreeHeap() / 1024
    );

    M5Cardputer.Display.println();
    M5Cardputer.Display.println("Press any key...");

    Serial.println("PocketOps initialized");
    Serial.printf(
        "Display: %d x %d\n",
        M5Cardputer.Display.width(),
        M5Cardputer.Display.height()
    );
}

void loop()
{
    M5Cardputer.update();

    if (M5Cardputer.Keyboard.isChange()) {
        if (M5Cardputer.Keyboard.isPressed()) {
            auto status = M5Cardputer.Keyboard.keysState();

            for (auto key : status.word) {
                M5Cardputer.Display.print(key);
                Serial.print(key);
            }
        }
    }

    delay(10);
}