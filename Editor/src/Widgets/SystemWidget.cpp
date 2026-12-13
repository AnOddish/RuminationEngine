#include "Widgets/SystemsWidget.h"

#include <Core/ServiceLocator.h>
#include <SceneManagement/SceneManager.h>

void SystemsWidget::OnImGuiRender(){
    auto& scene = *RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();
    const auto systems = scene.GetSystemInfo();

    ImGui::Begin("Active Systems");
    if (systems.empty()) {
        ImGui::TextDisabled("No systems are active in this scene.");
    }
    for (const auto& system : systems) {
        const char* callbackLabel = system.hasUpdate
            ? (system.hasFixedUpdate ? "Both" : "Update")
            : (system.hasFixedUpdate ? "Fixed Update" : "None");

        const bool isOpen = ImGui::TreeNode(system.name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("[%s]", callbackLabel);

        if (isOpen) {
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
