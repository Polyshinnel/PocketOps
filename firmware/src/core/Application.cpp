#include "core/Application.h"

namespace pocketops::core {

    Application::Application()
        : _renderer(_system.canvas())
    {
    }

    bool Application::begin()
    {
        return _system.begin();
    }

    void Application::update()
    {
        if (!isReady()) {
            return;
        }

        _system.update();
    }

    bool Application::isReady() const
    {
        return _system.isReady();
    }

    System& Application::system()
    {
        return _system;
    }

    ui::Renderer& Application::renderer()
    {
        return _renderer;
    }

}