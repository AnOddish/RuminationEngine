#include "Widgets/SystemsWidget.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>
#include <SceneManagement/Scene.h>
#include <Lua/LuaContext.h>

void SystemsWidget::OnImGuiRender(){
    using namespace RUM;
    auto& scene = ServiceLocator::Get<Scene>();
    auto systems = scene.GetSystemNames();
    ImGui::Begin("Systems");
    if (ImGui::Button("Add system")) {
        auto path = ServiceLocator::Get<ProjectManager>().FileOpenDialogue();
        System* newSystem = ServiceLocator::Get<LuaContext>().LoadLuaSystem(path);
        scene.AddSystem(newSystem);
    }
    for (auto& system : systems){
        ImGui::Selectable(system.c_str());
    }
    ImGui::End();
}