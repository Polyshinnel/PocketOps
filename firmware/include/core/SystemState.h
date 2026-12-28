#pragma once

#include <cstdint>

namespace pocketops::core {

enum class SystemState : uint8_t {
    Uninitialized,
    Initializing,
    Ready,
    Degraded,
    Failed
};

}