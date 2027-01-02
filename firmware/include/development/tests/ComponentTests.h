#pragma once

#include "ui/Renderer.h"

namespace pocketops::development::components {

void testComponents(ui::Renderer &renderer);
void testComponentStates(ui::Renderer &renderer);
void testComponentMemory(ui::Renderer &renderer);
void testProgressBars(ui::Renderer &renderer);
void testButtonLogic();
void testProgressBarLogic();
void testListLogic();
void testScrollPanelLogic();
void testScrollPanelOverflow();
void testScrollPanelRendering(ui::Renderer &renderer);
void testScrollPanelScrollbar();
void testScrollPanelRenderState(ui::Renderer &renderer);

} // namespace pocketops::development::components
