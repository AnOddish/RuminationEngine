#include "Widgets/SystemsWidget.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>
#include <Core/Logger.h>
#include <SceneManagement/Scene.h>
#include <Lua/LuaContext.h>

void SystemsWidget::OnImGuiRender(){
    using namespace RUM;
    auto& scene = ServiceLocator::Get<Scene>();
    auto systems = scene.GetSystemNames();
    ImGui::Begin("Systems");
    if (ImGui::Button("Add system")) {
        auto path = ServiceLocator::Get<ProjectManager>().FileOpenDialogue();
        auto result = ServiceLocator::Get<LuaContext>().LoadLuaSystem(path);
        if (result.system) {
            scene.AddSystem(std::move(result.system));
            mLoadError.clear();
        } else {
            mLoadError = result.error;
        }
    }
    if (!mLoadError.empty()) {
        ImGui::TextColored({1.f, 0.35f, 0.35f, 1.f}, mLoadError.c_str());
    }
    for (auto& system : systems){
        ImGui::Selectable(system.c_str());
    }
    ImGui::End();
}