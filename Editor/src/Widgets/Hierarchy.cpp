#include "Widgets/Hierarchy.h"

#include <Core/ServiceLocator.h>

#include <SceneManagement/ECS/Components.h>
#include <SceneManagement/ECS/Entity.h>
#include <SceneManagement/SceneManager.h>

#include <algorithm>
#include <iterator>

Hierarchy::Hierarchy(RUM::Entity* selectedEntity) : selectedEntity(selectedEntity) { }

void Hierarchy::OnImGuiRender() {
    auto* scene = RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();

    // add any new entities
    entities.clear();
    auto entityview = scene->mRegistry.GetView<RUM::TagComponent>();
    for (auto& entity : entityview){
        auto it = std::find_if(entities.begin(), entities.end(), [entity](const RUM::Entity& e) {
            return e.GetHandle() == entity;
        });
        if (it == entities.end()){
            entities.push_back(RUM::Entity(entity, &scene->mRegistry));
        }
    }
    // remove non valid entities from the list
    std::erase_if(entities, [&](RUM::Entity& entity) {
        return !entity.IsValid();
    });

    // the gui
    ImGui::Begin("Hierarchy");
    if (ImGui::Button("New Entity")) {
        ImGui::OpenPopup("EntityCreate");
    }

    if (ImGui::BeginPopup("EntityCreate")) {
        ImGui::SeparatorText("Entity Name");
        ImGui::InputTextWithHint("##EntityCreate", "entity name goes here!", entityNameString, sizeof(entityNameString));
        if(ImGui::Button("Create")) {
            RUM::Entity newEntity = scene->mRegistry.CreateEntity(std::string(entityNameString));
            entityNameString[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if(ImGui::Button("Cancel")) {
            entityNameString[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    if (entities.empty()) {
        ImGui::TextDisabled("No entities in scene");
    } else {
        for (auto it = entities.begin(); it != entities.end();) {
            std::string tag = it->Get<RUM::TagComponent>().tag;
            ImGui::PushID(static_cast<int>(it->GetHandle()));

            float buttonWidth = ImGui::GetFrameHeight();
            float spacing = ImGui::GetStyle().ItemSpacing.x;
            float selectableWidth =  ImGui::GetContentRegionAvail().x - buttonWidth - spacing;

            // if an entity is selected
            if (ImGui::Selectable(tag.c_str(), selectedEntity == &*it, 0, ImVec2(selectableWidth, 0.f))) {
                *selectedEntity = *it;
            }
            // rearrange the list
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
                scene->mRegistry.Destroy(*it);
                it = entities.erase(it);
            } else {
                it++;
            }
        }
    }

    ImGui::End();
}