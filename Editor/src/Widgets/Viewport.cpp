#include "Widgets/Viewport.h"

#include <Core/ServiceLocator.h>

void Viewport::OnImGuiRender() {
    auto& renderer = RUM::ServiceLocator::Get<RUM::Renderer>();
    ImGui::Begin("Viewport");
    ImVec2 size = ImGui::GetContentRegionAvail();
    renderer.ResizeViewport(static_cast<int>(size.x), static_cast<int>(size.y));
    ImGui::Image(
        renderer.GetViewportTexture(),
        size
    );
    ImGui::End();
}