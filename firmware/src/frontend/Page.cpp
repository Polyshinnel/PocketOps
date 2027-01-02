#include "frontend/Page.h"

namespace pocketops::frontend {

void Page::onEnter() {}

void Page::onExit() {}

void Page::onPause() {}

void Page::onResume() {}

void Page::update(uint32_t) {}

core::events::EventResult Page::handleEvent(const input::KeyEvent &) {
  return core::events::EventResult::Ignored;
}

} // namespace pocketops::frontend
