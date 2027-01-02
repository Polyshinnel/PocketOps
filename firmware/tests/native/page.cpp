#include "frontend/Page.h"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <type_traits>

using namespace pocketops;

using core::events::EventHandler;
using core::events::EventResult;

class TestPage final : public frontend::Page {
public:
  const char *title() const override { return "Test page"; }

  void render(ui::Renderer &) override {}
};

class LifecyclePage final : public frontend::Page {
public:
  int entered = 0;
  int exited = 0;
  int paused = 0;
  int resumed = 0;

  uint32_t lastUpdate = 0;

  const char *title() const override { return "Lifecycle"; }

  void onEnter() override { ++entered; }

  void onExit() override { ++exited; }

  void onPause() override { ++paused; }

  void onResume() override { ++resumed; }

  void update(uint32_t now) override { lastUpdate = now; }

  EventResult handleEvent(const input::KeyEvent &event) override {
    if (event.key == input::Key::Enter) {
      return EventResult::Consumed;
    }

    return EventResult::Ignored;
  }

  void render(ui::Renderer &) override {}
};

int main() {
  static_assert(std::is_abstract_v<frontend::Page>);

  static_assert(std::is_base_of_v<EventHandler, frontend::Page>);

  static_assert(std::has_virtual_destructor_v<frontend::Page>);

  static_assert(!std::is_copy_constructible_v<TestPage>);

  static_assert(!std::is_copy_assignable_v<TestPage>);

  TestPage basic;

  assert(std::strcmp(basic.title(), "Test page") == 0);

  std::puts("Page title: PASS");

  input::KeyEvent event{};

  assert(basic.handleEvent(event) == EventResult::Ignored);

  std::puts("Default event handling: PASS");

  basic.onEnter();
  basic.onPause();
  basic.onResume();
  basic.update(100);
  basic.onExit();

  std::puts("Default lifecycle: PASS");

  LifecyclePage lifecycle;

  frontend::Page &page = lifecycle;

  page.onEnter();

  assert(lifecycle.entered == 1);

  std::puts("Enter lifecycle: PASS");

  page.onPause();

  assert(lifecycle.paused == 1);

  std::puts("Pause lifecycle: PASS");

  page.onResume();

  assert(lifecycle.resumed == 1);

  std::puts("Resume lifecycle: PASS");

  page.update(12345);

  assert(lifecycle.lastUpdate == 12345);

  std::puts("Update lifecycle: PASS");

  page.onExit();

  assert(lifecycle.exited == 1);

  std::puts("Exit lifecycle: PASS");

  event.key = input::Key::Enter;

  EventHandler &handler = page;

  assert(handler.handleEvent(event) == EventResult::Consumed);

  std::puts("Polymorphic event handling: PASS");

  event.key = input::Key::Escape;

  assert(handler.handleEvent(event) == EventResult::Ignored);

  std::puts("Unhandled event propagation: PASS");

  std::printf("Page size: %zu bytes\n", sizeof(frontend::Page));

  std::puts("=== ALL PAGE TESTS PASSED ===");

  return 0;
}
