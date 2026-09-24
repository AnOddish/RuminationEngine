#include "EditorLayer.h"

#include <imgui.h>

#include "Widgets/Viewport.h"
#include "Widgets/Toolbar.h"

EditorLayer::EditorLayer(RUM::Renderer& renderer, RUM::ProjectManager& projectManager) : renderer(renderer), projectManager(projectManager) {}

void EditorLayer::OnAttach() {
    mWidgets.push_back(std::make_unique<Viewport>(renderer));  
    mWidgets.push_back(std::make_unique<Toolbar>(projectManager)); 
}

void EditorLayer::OnImGuiRender(){
    for (auto& widget : mWidgets){
        widget->OnImGuiRender();
    }
}
