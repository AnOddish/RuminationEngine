#include "EditorLayer.h"

#include <imgui.h>

EditorLayer::EditorLayer(RUM::Renderer& renderer) : renderer(renderer) {}

void EditorLayer::OnImGuiRender(){
    ImGui::Begin("Viewport");
    ImGui::End();
}