#include "Widgets/Inspector.h"

#include <SceneManagement/Components.h>

Inspector::Inspector(RUM::Scene& scene, entt::entity* currentEntity) : scene(scene), selectedEntity(currentEntity) {}

void Inspector::OnImGuiRender() {
    
    ImGui::Begin("Inspector");
    if (!scene.mRegistry.IsValid(*selectedEntity)){
        ImGui::SeparatorText("No Entity Selected");
        ImGui::End();
        return;
    }
    ImGui::SeparatorText(scene.mRegistry.Get<RUM::TagComponent>(*selectedEntity).tag.c_str());
    if (ImGui::Button("Rename")) {
        ImGui::OpenPopup("RenameEntity");
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete")){
        scene.mRegistry.Destroy(*selectedEntity);
    }

    if (ImGui::BeginPopup("RenameEntity")) {
        ImGui::InputTextWithHint("##EntityRename", "new Name", renameBuffer, sizeof(renameBuffer));
        if (ImGui::IsItemDeactivatedAfterEdit()) {
            scene.mRegistry.Patch<RUM::TagComponent>(*selectedEntity).tag = std::string(renameBuffer);
            renameBuffer[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    ImGui::End();
}