#include "Widgets/Inspector.h"


#include <SceneManagement/ECS/Components.h>
#include <SceneManagement/ECS/Entity.h>
#include <glm/gtc/type_ptr.hpp>

#include <Core/ServiceLocator.h>

Inspector::Inspector(RUM::Scene& scene, RUM::Entity* currentEntity) : scene(scene), selectedEntity(currentEntity) {}

void Inspector::OnImGuiRender() {
    
    ImGui::Begin("Inspector");
    if (!selectedEntity->IsValid()){
        ImGui::SeparatorText("No Entity Selected");
        ImGui::End();
        return;
    }
    ImGui::SeparatorText(selectedEntity->Get<RUM::TagComponent>().tag.c_str());
    if (ImGui::Button("Rename")) {
        ImGui::OpenPopup("RenameEntity");
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete")){
        scene.mRegistry.Destroy(*selectedEntity);
    }
    DrawAllComponents();
    ImGui::Separator();
    if (ImGui::Button("Add Component")){
        ImGui::OpenPopup("AddComponent");
    }

    if (ImGui::BeginPopup("RenameEntity")) {
        ImGui::InputTextWithHint("##EntityRename", "new Name", renameBuffer, sizeof(renameBuffer));
        if (ImGui::IsItemDeactivatedAfterEdit()) {
            scene.mRegistry.Patch<RUM::TagComponent>(selectedEntity->GetHandle()).tag = std::string(renameBuffer);
            renameBuffer[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopup("AddComponent")){
        const auto& components = scene.mRegistry.GetRegisteredComponents();
        ImGui::SeparatorText("Components");
        for (const auto& component : components) {
            if (ImGui::Selectable(component.second.name.c_str())){
                selectedEntity->AddComponent(component.second.name);
                //scene.mRegistry.AddComponent(*selectedEntity, component.second.name);
            }
        }
        ImGui::EndPopup();
    }
    ImGui::End();
}

void Inspector::DrawAllComponents() {
    for (auto& [id, info] : scene.mRegistry.GetRegisteredComponents()) {
        if (!info.has(*selectedEntity)) {
            continue;
        }

        entt::meta_any component = info.get(*selectedEntity);

        if (!component){
            continue;
        }
        if (ImGui::CollapsingHeader(info.name.c_str())) {
            DrawComponent(component);
            std::string label = "Remove##" + std::to_string(id);
            if (ImGui::Button(label.c_str())) {
                info.remove(*selectedEntity);
            }
        }
    }
}

void Inspector::DrawComponent(entt::meta_any& component) {
    entt::meta_type type = component.type();

    for (auto&& [id, data] : type.data()) {
        entt::meta_any value = data.get(component);
        
        if (!value) {
            continue;
        }

        DrawValue(id, data, value);
    }
}

void Inspector::DrawValue(entt::id_type id, entt::meta_data data, entt::meta_any& value) {
    std::string label{data.name()};

    if (label.empty()) {
        label = "Unnamed";
    }
    std::string imguiLabel = label + "##" + std::to_string(id);

    entt::meta_type type = value.type();
    if (type == entt::resolve<float>()) {
        float& val = value.cast<float&>();
        ImGui::DragFloat(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<int>()) {
        int& val = value.cast<int&>();
        ImGui::DragInt(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<bool>()) {
        bool& val = value.cast<bool&>();
        ImGui::Checkbox(imguiLabel.c_str(), &val);
    } else if (type == entt::resolve<glm::vec2>()) {
        glm::vec2& val = value.cast<glm::vec2&>();
        ImGui::DragFloat2(imguiLabel.c_str(), glm::value_ptr(val));
    } else if (type == entt::resolve<RUM::AssetID>()) {
        RUM::AssetID& val = value.cast<RUM::AssetID&>();
        DrawImage(val);
    }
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
        for (auto& pickableAsset : assetManager.GetAssetIDs()) {
            if(ImGui::Selectable(pickableAsset.fileName.c_str())){
                asset = pickableAsset;
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndPopup();
    }
}