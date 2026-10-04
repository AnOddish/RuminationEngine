#include "Widgets/SystemsWidget.h"

#include <Core/ServiceLocator.h>
#include <SceneManagement/Scene.h>

void SystemsWidget::OnImGuiRender(){
    auto& scene = RUM::ServiceLocator::Get<RUM::Scene>();
    const auto systems = scene.GetSystemInfo();

    ImGui::Begin("Active Systems");
    if (systems.empty()) {
        ImGui::TextDisabled("No systems are active in this scene.");
    }
    for (const auto& system : systems) {
        if (ImGui::TreeNode(system.name.c_str())) {
            if (system.requiredComponents.empty()) {
                ImGui::TextDisabled("No component requirements.");
            } else {
                ImGui::TextDisabled("Requires:");
                for (const auto& component : system.requiredComponents) {
                    ImGui::BulletText("%s", component.c_str());
                }
            }
            ImGui::TreePop();
        }
    }
    ImGui::End();
}
