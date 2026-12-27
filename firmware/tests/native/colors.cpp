#include "hal/Color.h"
#include "ui/theme/Theme.h"

#include <iostream>

namespace color = pocketops::hal::color;
namespace theme = pocketops::ui::theme;

static_assert(color::rgb(0, 0, 0) == 0x0000);
static_assert(color::rgb(255, 255, 255) == 0xFFFF);

static_assert(color::rgb(255, 0, 0) == 0xF800);
static_assert(color::rgb(0, 255, 0) == 0x07E0);
static_assert(color::rgb(0, 0, 255) == 0x001F);

static_assert(color::fromHex(0xFFFFFF) == color::White);
static_assert(color::fromHex(0xFF0000) == color::Red);
static_assert(color::fromHex(0x00FF00) == color::Green);
static_assert(color::fromHex(0x0000FF) == color::Blue);

static_assert(theme::Background != theme::Text);
static_assert(theme::Accent != theme::OnAccent);

int main() {
    std::cout << "All color tests passed\n";
    return 0;
}