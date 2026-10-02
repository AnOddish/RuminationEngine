#include "EditorLayer.h"

#include <imgui.h>

#include "Widgets/Viewport.h"
#include "Widgets/Toolbar.h"
#include "Widgets/Hierarchy.h"
#include "Widgets/Inspector.h"
#include "Widgets/AssetViewer.h"
#include "Widgets/SystemsWidget.h"

EditorLayer::EditorLayer(RUM::Scene& scene) : scene(scene), selectedEntity(entt::null, &scene.mRegistry){

}

void EditorLayer::OnAttach() {
    mWidgets.push_back(std::make_unique<Viewport>());  
    mWidgets.push_back(std::make_unique<Toolbar>());
    mWidgets.push_back(std::make_unique<Hierarchy>(scene, &selectedEntity));
    mWidgets.push_back(std::make_unique<Inspector>(scene, &selectedEntity));
    mWidgets.push_back(std::make_unique<AssetViewer>());
    mWidgets.push_back(std::make_unique<SystemsWidget>());

}

void EditorLayer::OnImGuiRender(){
    for (auto& widget : mWidgets){
        widget->OnImGuiRender();
    }
}
