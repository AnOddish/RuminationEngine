#include "Widgets/AssetViewer.h"

#include <Core/AssetManager.h>
#include <Core/ServiceLocator.h>
#include <Lua/LuaContext.h>
#include <SceneManagement/Scene.h>

#include <algorithm>

const char* FieldTypeName(RUM::LuaFieldType type) {
    switch (type) {
        case RUM::LuaFieldType::Boolean: return "Boolean";
        case RUM::LuaFieldType::Number:  return "Number";
        case RUM::LuaFieldType::Vec2:    return "Vec2";
        case RUM::LuaFieldType::String:  return "String";
        default:                         return "Unknown";
    }
}

void AssetViewer::OnImGuiRender() {
    auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
    ImGui::Begin("Asset Manager");
    if (ImGui::BeginTabBar("AssetViewer")){
        if (ImGui::BeginTabItem("Textures")) {
            auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
            if (ImGui::Button("Import Texture")) {
                std::filesystem::path path = projectManager.FileOpenDialogue();
                assetManager.ImportTexture(path);
            }
            ImGui::Separator();
            auto assets = assetManager.GetAssetIDs();
            if (assets.empty()) {
                ImGui::TextDisabled("No textures loaded.");
            } else {
                std::sort(assets.begin(), assets.end(), [](const RUM::AssetID& a, const RUM::AssetID& b) {
                    return a.fileName < b.fileName;
                });
                for (auto& asset : assets) {
                    ImGui::Image(assetManager.GetTexture(asset), {100, 100});
                    ImGui::Text("%s", asset.fileName.c_str());
                }
            }

            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lua Components")) {
            auto& scene = RUM::ServiceLocator::Get<RUM::Scene>();
            if (ImGui::Button("Load new component")){
                std::filesystem::path path = projectManager.FileOpenDialogue();
                auto result = RUM::ServiceLocator::Get<RUM::LuaContext>().LoadLuaComponent(path);
                if (result.schema) {
                    scene.mRegistry.RegisterLuaComponent(result.schema.value(), mLoadError);
                } else {
                    mLoadError = result.error;
                }
            }
            if (!mLoadError.empty()) {
                ImGui::TextColored({1.f, 0.35f, 0.35f, 1.f}, "%s", mLoadError.c_str());
            }
            ImGui::Separator();

            const auto& components = scene.mRegistry.GetLuaComponents();
            if (components.empty()) {
                ImGui::TextDisabled("No lua components loaded.");
            } else {
                for (const auto& [name, schema] : components) {
                    if (ImGui::TreeNode(name.c_str())) {
                        ImGui::TextDisabled(
                            "%zu fields",
                            schema.fields.size()
                        );

                        for (const auto& field : schema.fields) {
                            ImGui::BulletText(
                                "%s  (%s)",
                                field.name.c_str(),
                                FieldTypeName(field.type)
                            );
                        }

                        ImGui::TreePop();
                    }
                }
            }

            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::End();
}