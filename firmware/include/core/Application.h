#pragma once

#include "core/System.h"
#include "ui/Renderer.h"

namespace pocketops::core {

    class Application {
        public:
            Application();

            Application(const Application&) = delete;
            Application& operator=(const Application&) = delete;

            bool begin();
            void update();

            bool isReady() const;

            System& system();
            ui::Renderer& renderer();

        private:
            System _system;
            ui::Renderer _renderer;
        };

}