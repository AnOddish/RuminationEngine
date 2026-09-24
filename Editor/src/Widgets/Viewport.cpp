#include "Widgets/Viewport.h"

Viewport::Viewport(RUM::Renderer& renderer) : renderer(renderer) {}

void Viewport::OnImGuiRender() {
    ImGui::Begin("Viewport");
    ImVec2 size = ImGui::GetContentRegionAvail();
    renderer.ResizeViewport(static_cast<int>(size.x), static_cast<int>(size.y));
    ImGui::Image(
        renderer.GetViewportTexture(),
        size
    );
    ImGui::End();
}