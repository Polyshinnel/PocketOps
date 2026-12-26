#pragma once

#include "ui/geometry/Point.h"
#include "ui/geometry/Size.h"

namespace pocketops::ui {

    struct Rect {
        int32_t x = 0;
        int32_t y = 0;
        int32_t width = 0;
        int32_t height = 0;

        int32_t left() const;
        int32_t top() const;
        int32_t right() const;
        int32_t bottom() const;

        Point position() const;
        Point center() const;
        Size size() const;

        bool isEmpty() const;
        bool contains(Point point) const;
        bool intersects(const Rect& other) const;

        Rect intersection(const Rect& other) const;
        Rect inset(int32_t padding) const;
        Rect translated(int32_t dx, int32_t dy) const;
    };

}