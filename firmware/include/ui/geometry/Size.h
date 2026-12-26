#pragma once

#include <cstdint>

namespace pocketops::ui {

    struct Size {
        int32_t width = 0;
        int32_t height = 0;

        bool isEmpty() const {
            return width <= 0 || height <= 0;
        }
    };

}