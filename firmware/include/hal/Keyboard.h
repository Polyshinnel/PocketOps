#pragma once

#include <cstdint>

namespace pocketops::hal {

    class Keyboard {
    public:
        void update();

        uint64_t current() const;
        uint64_t previous() const;

        uint64_t pressed() const;
        uint64_t released() const;
        uint64_t changed() const;

    private:
        uint64_t _current = 0;
        uint64_t _previous = 0;
    };

}