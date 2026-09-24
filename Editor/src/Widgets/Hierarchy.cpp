#include "Widgets/Hierarchy.h"

#include <algorithm>
#include <iterator>

Hierarchy::Hierarchy(RUM::Scene& scene) : scene(scene) {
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
    for (auto it = entities.begin(); it != entities.end(); it++) {
        std::string tag = scene.mRegistry.get<RUM::TagComponent>(*it).tag;
        ImGui::Selectable(tag.c_str());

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

    }

    ImGui::End();
}