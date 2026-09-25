#include "Widgets/Hierarchy.h"

#include <algorithm>
#include <iterator>

Hierarchy::Hierarchy(RUM::Scene& scene, entt::entity* selectedEntity) : scene(scene), selectedEntity(selectedEntity) {
    for (int i = 0; i < 10; i++) {
        entt::entity entity = scene.mRegistry.create();
        scene.mRegistry.emplace<RUM::TagComponent>(entity, std::to_string(i));
    }

}

void Hierarchy::OnImGuiRender() {
    // add any new entities
    auto entityview = scene.mRegistry.view<RUM::TagComponent>();
    for (auto& entity : entityview){
        auto it = std::find(entities.begin(), entities.end(), entity);
        if (it == entities.end()){
            entities.push_back(entity);
        }
    }
    // the gui
    ImGui::Begin("Hierarchy");
    if (ImGui::Button("New Entity")) {
        ImGui::OpenPopup("EntityCreate");
    }

    if (ImGui::BeginPopup("EntityCreate")) {
        ImGui::SeparatorText("Entity Name");
        ImGui::InputTextWithHint("##EntityCreate", "entity name goes here!", entityNameString, sizeof(entityNameString));
        if (ImGui::IsItemDeactivatedAfterEdit()) {
            entt::entity newEntity = scene.mRegistry.create();
            scene.mRegistry.emplace<RUM::TagComponent>(newEntity, std::string(entityNameString));
            entityNameString[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    for (auto it = entities.begin(); it != entities.end();) {
        std::string tag = scene.mRegistry.get<RUM::TagComponent>(*it).tag;
        ImGui::PushID(static_cast<int>(*it));

        float buttonWidth = ImGui::GetFrameHeight();
        float spacing = ImGui::GetStyle().ItemSpacing.x;
        float selectableWidth =  ImGui::GetContentRegionAvail().x - buttonWidth - spacing;

        if (ImGui::Selectable(tag.c_str(), selectedEntity == &*it, 0, ImVec2(selectableWidth, 0.f))) {
            *selectedEntity = *it;
        }
        if (ImGui::IsItemActive() && !ImGui::IsItemHovered()) {
            int drag_direction = (ImGui::GetMouseDragDelta(0).y < 0.0f ? -1 : 1);
            if (drag_direction < 0 && it != entities.begin()) {
                auto prev = std::prev(it);
                std::iter_swap(it, prev);
            } else {
                auto next = std::next(it);
                if (next != entities.end()){
                    std::iter_swap(it, next);
                }
            }
        }
        ImGui::SameLine();
        bool deleteEntity = ImGui::SmallButton("X");
        ImGui::PopID();

        if (deleteEntity) {
            scene.mRegistry.destroy(*it);
            it = entities.erase(it);
        } else {
            it++;
        }
    }

    ImGui::End();
}