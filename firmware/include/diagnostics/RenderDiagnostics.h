#pragma once

#include "ui/Renderer.h"

namespace pocketops::diagnostics::renderer {

struct Snapshot {
    ui::Size display;
    ui::Size latin;
    ui::Size cyrillic;
    ui::Size ascii;
};

Snapshot capture(ui::Renderer& renderer);

void print(const Snapshot& snapshot);
void print(ui::Renderer& renderer);

}