#include "EditorLayer.h"

#include <imgui.h>

#include "Widgets/Viewport.h"
#include "Widgets/Toolbar.h"
#include "Widgets/Hierarchy.h"
#include "Widgets/Inspector.h"
#include "Widgets/AssetViewer.h"

EditorLayer::EditorLayer(RUM::Renderer& renderer, RUM::ProjectManager& projectManager, RUM::Scene& scene) 
    : renderer(renderer), projectManager(projectManager), scene(scene), selectedEntity(entt::null, &scene.mRegistry) {
    }

void EditorLayer::OnAttach() {
    mWidgets.push_back(std::make_unique<Viewport>(renderer));  
    mWidgets.push_back(std::make_unique<Toolbar>(projectManager));
    mWidgets.push_back(std::make_unique<Hierarchy>(scene, &selectedEntity));
    mWidgets.push_back(std::make_unique<Inspector>(scene, &selectedEntity));
    mWidgets.push_back(std::make_unique<AssetViewer>(projectManager));

}

void EditorLayer::OnImGuiRender(){
    for (auto& widget : mWidgets){
        widget->OnImGuiRender();
    }
}
