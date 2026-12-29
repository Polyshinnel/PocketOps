#pragma once

#include <cstdint>

namespace pocketops::diagnostics::memory {

    struct Snapshot {
        uint32_t heapSize;
        uint32_t freeHeap;
        uint32_t minFreeHeap;
        uint32_t maxAllocHeap;

        uint32_t psramSize;
        uint32_t freePsram;
    };

    Snapshot capture();

    void print(const Snapshot& snapshot);
    void print();

}