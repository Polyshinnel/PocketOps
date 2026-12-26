#include "hal/Speaker.h"

#include <M5Unified.h>

namespace pocketops::hal {

    bool Speaker::begin() {
        auto& speaker = M5.Speaker;

        if (!speaker.isEnabled()) {
            return false;
        }

        if (!speaker.isRunning()) {
            if (!speaker.begin()) {
                return false;
            }
        }

        speaker.setVolume(64);

        return true;
    }

    void Speaker::setVolume(uint8_t volume) {
        M5.Speaker.setVolume(volume);
    }

    uint8_t Speaker::volume() const {
        return M5.Speaker.getVolume();
    }

    bool Speaker::tone(
        uint32_t frequencyHz,
        uint32_t durationMs
    ) {
        if (
            frequencyHz == 0 ||
            durationMs == 0 ||
            durationMs == UINT32_MAX
        ) {
            return false;
        }

        return M5.Speaker.tone(
            static_cast<float>(frequencyHz),
            durationMs,
            Channel,
            true
        );
    }

    void Speaker::stop() {
        M5.Speaker.stop(Channel);
    }

    bool Speaker::isPlaying() const {
        return M5.Speaker.isPlaying(Channel) != 0;
    }

}