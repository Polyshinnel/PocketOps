#include "ui/geometry/Rect.h"

#include <algorithm>

namespace pocketops::ui {

    int32_t Rect::left() const {
        return x;
    }

    int32_t Rect::top() const {
        return y;
    }

    int32_t Rect::right() const {
        return x + width;
    }

    int32_t Rect::bottom() const {
        return y + height;
    }

    Point Rect::position() const {
        return {x, y};
    }

    Point Rect::center() const {
        return {
            x + width / 2,
            y + height / 2
        };
    }

    Size Rect::size() const {
        return {width, height};
    }

    bool Rect::isEmpty() const {
        return width <= 0 || height <= 0;
    }

    bool Rect::contains(Point point) const {
        return !isEmpty()
            && point.x >= left()
            && point.x < right()
            && point.y >= top()
            && point.y < bottom();
    }

    bool Rect::intersects(const Rect& other) const {
        return !isEmpty()
            && !other.isEmpty()
            && left() < other.right()
            && right() > other.left()
            && top() < other.bottom()
            && bottom() > other.top();
    }

    Rect Rect::intersection(const Rect& other) const {
        if (!intersects(other)) {
            return {};
        }

        const int32_t l = std::max(left(), other.left());
        const int32_t t = std::max(top(), other.top());
        const int32_t r = std::min(right(), other.right());
        const int32_t b = std::min(bottom(), other.bottom());

        return {l, t, r - l, b - t};
    }

    Rect Rect::inset(int32_t padding) const {
        return {
            x + padding,
            y + padding,
            std::max<int32_t>(0, width - padding * 2),
            std::max<int32_t>(0, height - padding * 2)
        };
    }

    Rect Rect::translated(int32_t dx, int32_t dy) const {
        return {
            x + dx,
            y + dy,
            width,
            height
        };
    }

}