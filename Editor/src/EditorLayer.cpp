#include "EditorLayer.h"

#include <imgui.h>

EditorLayer::EditorLayer(RUM::Renderer& renderer) : renderer(renderer) {}

void EditorLayer::OnImGuiRender(){
    Viewport();
}

void EditorLayer::Viewport() {
    ImGui::Begin("Viewport");
    ImVec2 size = ImGui::GetContentRegionAvail();
    renderer.ResizeViewport(static_cast<int>(size.x), static_cast<int>(size.y));
    ImGui::Image(
        renderer.GetViewportTexture(),
        size
    );
    ImGui::End();
}