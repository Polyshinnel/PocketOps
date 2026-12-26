#pragma once

#include <cstdint>

namespace pocketops::hal {

    class Speaker {
    public:
        bool begin();

        void setVolume(uint8_t volume);
        uint8_t volume() const;

        bool tone(
            uint32_t frequencyHz,
            uint32_t durationMs
        );

        void stop();
        bool isPlaying() const;

    private:
        static constexpr uint8_t Channel = 0;
    };

}