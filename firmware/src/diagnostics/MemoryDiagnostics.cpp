#include "diagnostics/MemoryDiagnostics.h"

#include <Arduino.h>

namespace pocketops::diagnostics::memory {

Snapshot capture()
{
    return {
        ESP.getHeapSize(),
        ESP.getFreeHeap(),
        ESP.getMinFreeHeap(),
        ESP.getMaxAllocHeap(),
        ESP.getPsramSize(),
        ESP.getFreePsram()
    };
}

void print(const Snapshot& snapshot)
{
    Serial.println("=== MEMORY DIAGNOSTICS ===");

    Serial.printf(
        "Heap size: %lu bytes\n",
        static_cast<unsigned long>(snapshot.heapSize)
    );

    Serial.printf(
        "Free heap: %lu bytes\n",
        static_cast<unsigned long>(snapshot.freeHeap)
    );

    Serial.printf(
        "Min free heap: %lu bytes\n",
        static_cast<unsigned long>(snapshot.minFreeHeap)
    );

    Serial.printf(
        "Max alloc heap: %lu bytes\n",
        static_cast<unsigned long>(snapshot.maxAllocHeap)
    );

    Serial.printf(
        "PSRAM size: %lu bytes\n",
        static_cast<unsigned long>(snapshot.psramSize)
    );

    Serial.printf(
        "Free PSRAM: %lu bytes\n",
        static_cast<unsigned long>(snapshot.freePsram)
    );

    Serial.println("==========================");
}

void print()
{
    print(capture());
}

}