#include "Widgets/Inspector.h"


#include <SceneManagement/ECS/Components.h>
#include <SceneManagement/ECS/Entity.h>
#include <SceneManagement/SceneManager.h>

#include <Physics/PhysicsComponents.h>

#include <Core/ServiceLocator.h>

#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cfloat>


float GetPropertyLabelColumnWidth() {
    const float availableWidth = ImGui::GetContentRegionAvail().x;
    return std::max(1.0f, availableWidth * 0.42f);
}

Inspector::Inspector(RUM::Entity* currentEntity) : selectedEntity(currentEntity) {}

void Inspector::OnImGuiRender() {
    auto* scene = RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();

    ImGui::Begin("Inspector");
    if (!scene->mRegistry.mRegistry.valid(selectedEntity->GetHandle())){
        ImGui::TextDisabled("No Entity Selected");
        ImGui::End();
        return;
    }
    ImGui::Text("%s", selectedEntity->Get<RUM::TagComponent>().tag.c_str());
    ImGui::SameLine();
    if (ImGui::Button("Rename")) {
        ImGui::OpenPopup("RenameEntity");
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete")){
        scene->mRegistry.Destroy(*selectedEntity);
    }
    DrawAllComponents();
    ImGui::Separator();
    if (ImGui::Button("Add Component")){
        ImGui::OpenPopup("AddComponent");
    }

    if (ImGui::BeginPopup("RenameEntity")) {
        ImGui::InputTextWithHint("##EntityRename", "new Name", renameBuffer, sizeof(renameBuffer));
        if (ImGui::IsItemDeactivatedAfterEdit()) {
            scene->mRegistry.Patch<RUM::TagComponent>(selectedEntity->GetHandle(), [&](auto& tag) {
                tag.tag = std::string(renameBuffer);
            });
            renameBuffer[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("AddComponent")){
        const auto& components = scene->mRegistry.GetRegisteredComponents();
        ImGui::SeparatorText("Native Components");
        for (const auto& [id, info] : components) {
            if (info.has(*selectedEntity)){
                continue;
            }
            if (ImGui::Selectable(info.name.c_str())){
                selectedEntity->AddComponent(info.name);
            }
        }
        ImGui::SeparatorText("Lua Components");
        const auto& luaComponents = scene->mRegistry.GetLuaComponents();
        for (const auto& [name, schema] : luaComponents) {
            if (selectedEntity->GetLuaComponentData(name) != nullptr){
                continue;
            }

            if (ImGui::Selectable(name.c_str())) {
                selectedEntity->AddComponent(name);
            }
        }
        ImGui::EndPopup();
    }
    ImGui::End();
}

void Inspector::DrawAllComponents() {
    auto* scene = RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();

    for (auto& [id, info] : scene->mRegistry.GetRegisteredComponents()) {
        if (!info.has(*selectedEntity)) {
            continue;
        }

        entt::meta_any component = info.get(*selectedEntity);

        if (!component){
            continue;
        }
            const bool expanded = ImGui::CollapsingHeader(
                info.name.c_str(),
                ImGuiTreeNodeFlags_AllowOverlap
            );

            const float buttonWidth =
                ImGui::CalcTextSize("Remove").x +
                ImGui::GetStyle().FramePadding.x * 2.0f;

            ImGui::SameLine(
                ImGui::GetWindowWidth() -
                ImGui::GetStyle().WindowPadding.x -
                buttonWidth
            );

            ImGui::PushID(static_cast<int>(id));
            const bool remove = ImGui::SmallButton("Remove");
            ImGui::PopID();

            if (remove) {
                info.remove(*selectedEntity);
                continue;
            }

            if (expanded) {
                ImGui::PushID(info.name.c_str());
                bool changed = DrawComponent(component);
                auto entity = selectedEntity->GetHandle();

                auto type = component.type();
                if (changed && type == entt::resolve<RUM::TransformComponent>()) {
                    scene->mRegistry.Patch<RUM::TransformComponent>(entity, [](auto&){}); 
                }else if (changed && type == entt::resolve<RUM::RigidbodyComponent>()) {
                    scene->mRegistry.Patch<RUM::RigidbodyComponent>(entity, [](auto&){}); 
                }else if (changed && type == entt::resolve<RUM::ColliderComponent>()) {
                    scene->mRegistry.Patch<RUM::ColliderComponent>(entity, [](auto&){}); 
                }else if (changed && type == entt::resolve<RUM::VelocityComponent>()) {
                    scene->mRegistry.Patch < RUM::VelocityComponent>(entity, [](auto&) {});
                }
                ImGui::PopID();
            }
    }

    for (auto& [name, schema] : scene->mRegistry.GetLuaComponents()) {
        auto* data = selectedEntity->GetLuaComponentData(name);
        if (!data) {
            continue;
        }

        const bool expanded = ImGui::CollapsingHeader(
            name.c_str(),
            ImGuiTreeNodeFlags_AllowOverlap
        );

        const float buttonWidth =
            ImGui::CalcTextSize("Remove").x +
            ImGui::GetStyle().FramePadding.x * 2.0f;

        ImGui::SameLine(
            ImGui::GetWindowWidth() -
            ImGui::GetStyle().WindowPadding.x -
            buttonWidth
        );

        ImGui::PushID(name.c_str());
        const bool remove = ImGui::SmallButton("Remove");
        ImGui::PopID();

        if (remove) {
            scene->mRegistry.RemoveLuaComponent(*selectedEntity, name);
            continue;
        }

        if (expanded) {
            ImGui::PushID(name.c_str());
            DrawComponent(data, schema);
            ImGui::PopID();
        }
    }
}

bool Inspector::DrawComponent(entt::meta_any& component) {
    entt::meta_type type = component.type();
    const float labelColumnWidth = GetPropertyLabelColumnWidth();
    const ImVec2 cellPadding = ImGui::GetStyle().CellPadding;
    ImGui::PushStyleVar(
        ImGuiStyleVar_CellPadding,
        ImVec2(cellPadding.x + 6.0f, cellPadding.y));

    if (!ImGui::BeginTable(
            "NativeComponentFieldsAligned", 2,
            ImGuiTableFlags_SizingStretchProp |
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersInnerV |
            ImGuiTableFlags_NoSavedSettings)) {
        ImGui::PopStyleVar();
        return false;
    }

    ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, labelColumnWidth);
    ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

    bool changed = false;

    for (auto&& [id, data] : type.data()) {
        entt::meta_any value = data.get(component);
        
        if (!value) {
            continue;
        }

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        std::string label{data.name()};
        if (label.empty()) {
            label = "Unnamed";
        }
        ImGui::AlignTextToFramePadding();
        ImGui::TextWrapped("%s", label.c_str());

        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::PushID(static_cast<int>(id));
        changed |= DrawValue(value);
        ImGui::PopID();
    }

    ImGui::EndTable();
    ImGui::PopStyleVar();
    return changed;
}

void Inspector::DrawComponent(RUM::LuaComponentData* data, const RUM::LuaComponentSchema& schema) {
    const float labelColumnWidth = GetPropertyLabelColumnWidth();
    const ImVec2 cellPadding = ImGui::GetStyle().CellPadding;
    ImGui::PushStyleVar(
        ImGuiStyleVar_CellPadding,
        ImVec2(cellPadding.x + 6.0f, cellPadding.y));

    if (!data || !ImGui::BeginTable(
            "LuaComponentFieldsAligned", 2,
            ImGuiTableFlags_SizingStretchProp |
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersInnerV |
            ImGuiTableFlags_NoSavedSettings)) {
        ImGui::PopStyleVar();
        return;
    }

    ImGui::TableSetupColumn("Property", ImGuiTableColumnFlags_WidthFixed, labelColumnWidth);
    ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthStretch);

    for (const auto& field : schema.fields) {
        auto value = data->fields.find(field.name);
        if (value == data->fields.end()) {
            continue;
        }

        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::AlignTextToFramePadding();
        ImGui::TextWrapped("%s", field.name.c_str());

        ImGui::TableSetColumnIndex(1);
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::PushID(field.name.c_str());

        std::visit([&](auto& item) {
            using T = std::decay_t<decltype(item)>;

            if constexpr (std::is_same_v<T, bool>) {
                ImGui::Checkbox("##value", &item);
            } else if constexpr (std::is_same_v<T, int>) {
                ImGui::DragInt("##value", &item);
            } else if constexpr (std::is_same_v<T, float>) {
                ImGui::DragFloat("##value", &item);
            } else if constexpr (std::is_same_v<T, glm::vec2>) {
                ImGui::DragFloat2("##value", &item.x);
            } else if constexpr (std::is_same_v<T, std::string>) {
                char buffer[256]{};
                std::snprintf(buffer, sizeof(buffer), "%s", item.c_str());
                if (ImGui::InputText("##value", buffer, sizeof(buffer))) {
                    item = buffer;
                }
            }
        }, value->second);

        ImGui::PopID();
    }

    ImGui::EndTable();
    ImGui::PopStyleVar();
}


bool Inspector::DrawValue(entt::meta_any& value) {
    std::string imguiLabel = "##value";
    bool changed = false;
    entt::meta_type type = value.type();
    if (type == entt::resolve<float>()) {
        float& val = value.cast<float&>();
        changed |= ImGui::DragFloat(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<int>()) {
        int& val = value.cast<int&>();
        changed |= ImGui::DragInt(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<bool>()) {
        bool& val = value.cast<bool&>();
        changed |= ImGui::Checkbox(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<glm::vec2>()) {
        glm::vec2& val = value.cast<glm::vec2&>();
        changed |= ImGui::DragFloat2(imguiLabel.c_str(), glm::value_ptr(val));
    } else if (type == entt::resolve<RUM::AssetID>()) {
        RUM::AssetID& val = value.cast<RUM::AssetID&>();
        DrawImage(val);
    } else if (type == entt::resolve<std::variant<RUM::BoxCollider, RUM::CircleCollider>>()){
        auto& shape = value.cast<std::variant<RUM::BoxCollider, RUM::CircleCollider>&>();

        const char* shapeNames[] = {"Box", "Circle"};
        int selected = static_cast<int>(shape.index());

        if ((changed |= ImGui::Combo("Shape", &selected, shapeNames, IM_ARRAYSIZE(shapeNames)))) {
            if (selected == 0) {
                shape.emplace<RUM::BoxCollider>();
            } else {
                shape.emplace<RUM::CircleCollider>();
            }
        }

        std::visit([&](auto& geometry) {
            using T = std::decay_t<decltype(geometry)>;

            if constexpr (std::is_same_v<T, RUM::BoxCollider>) {
                changed |= ImGui::DragFloat2("Size", &geometry.size.x);
            } else {
                changed |= ImGui::DragFloat("Radius", &geometry.radius);
            }
        }, shape);
    } else if (type == entt::resolve<RUM::BodyType>()){
        const char* names[] = {"Static", "Kinematic", "Dynamic"};
        auto& bodyType = value.cast<RUM::BodyType&>();
        int selected = static_cast<int>(bodyType);

        if ((changed |= ImGui::Combo("##value", &selected, names, IM_ARRAYSIZE(names)))) {
            bodyType = static_cast<RUM::BodyType>(selected);
        }
    }

    return changed;
}

void Inspector::DrawImage(RUM::AssetID& asset) {
    auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
    SDL_Texture* tex = assetManager.GetTexture(asset);
    ImGui::Image(tex, {100.f, 100.f}); 
    ImGui::SameLine();
    std::string buttonName;
    if (asset.fileName.empty()) {
        buttonName = "No Texture selected";
    } else {
        buttonName = asset.fileName + "##" + std::to_string(asset.id);
    }
    if (ImGui::Button(buttonName.c_str())) {
        ImGui::OpenPopup("TexturePicker");
    };

    if (ImGui::BeginPopup("TexturePicker")){
        ImGui::SeparatorText("Select a texture");
        auto pickableAssets = assetManager.GetAssetIDs();
        std::sort(pickableAssets.begin(), pickableAssets.end(), [](const RUM::AssetID& a, const RUM::AssetID& b) {
            return a.fileName < b.fileName;
            });
        for (auto& pickableAsset : pickableAssets) {
            if(ImGui::Selectable(pickableAsset.fileName.c_str())){
                asset = pickableAsset;
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndPopup();
    }
}
