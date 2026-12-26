#include "ui/geometry/Rect.h"

#include <cassert>
#include <iostream>

using namespace pocketops::ui;

int main() {
    const Rect a{10, 20, 100, 50};

    assert(a.left() == 10);
    assert(a.top() == 20);
    assert(a.right() == 110);
    assert(a.bottom() == 70);

    assert(a.contains({10, 20}));
    assert(a.contains({109, 69}));
    assert(!a.contains({110, 70}));
    assert(!a.contains({9, 20}));

    const Point center = a.center();

    assert(center.x == 60);
    assert(center.y == 45);

    const Rect b{50, 40, 100, 50};

    assert(a.intersects(b));

    const Rect overlap = a.intersection(b);

    assert(overlap.x == 50);
    assert(overlap.y == 40);
    assert(overlap.width == 60);
    assert(overlap.height == 30);

    const Rect inner = a.inset(5);

    assert(inner.x == 15);
    assert(inner.y == 25);
    assert(inner.width == 90);
    assert(inner.height == 40);

    const Rect moved = a.translated(10, -5);

    assert(moved.x == 20);
    assert(moved.y == 15);

    const Rect empty{};
    const Rect adjacent{110, 20, 10, 10};

    assert(empty.isEmpty());
    assert(!empty.contains({0, 0}));
    assert(!a.intersects(empty));
    assert(!a.intersects(adjacent));
    assert(a.intersection(adjacent).isEmpty());
    assert(a.inset(100).isEmpty());

    std::cout << "All geometry tests passed\n";

    return 0;
}