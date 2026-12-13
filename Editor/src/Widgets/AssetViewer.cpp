#include "Widgets/AssetViewer.h"

#include <Core/AssetManager.h>
#include <Core/ServiceLocator.h>
#include <Lua/LuaContext.h>
#include <Lua/LuaSystem.h>
#include <SceneManagement/SceneManager.h>

#include <algorithm>

namespace {
const char* FieldTypeName(RUM::LuaFieldType type) {
    switch (type) {
        case RUM::LuaFieldType::Boolean: return "Boolean";
        case RUM::LuaFieldType::Number:  return "Number";
        case RUM::LuaFieldType::Vec2:    return "Vec2";
        case RUM::LuaFieldType::String:  return "String";
        default:                         return "Unknown";
    }
}
}

void AssetViewer::OnImGuiRender() {
    auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
    auto& scene = *RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();
    auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
    auto& luaContext = RUM::ServiceLocator::Get<RUM::LuaContext>();

    ImGui::Begin("Asset Manager");
    if (ImGui::BeginTabBar("AssetViewer")){
        if (ImGui::BeginTabItem("Textures")) {
            mActiveTab = AssetTabs::Textures;
            auto assets = assetManager.GetAssetIDs();
            if (assets.empty()) {
                ImGui::TextDisabled("No textures loaded.");
            } else {
                std::sort(assets.begin(), assets.end(), [](const RUM::AssetID& a, const RUM::AssetID& b) {
                    return a.fileName < b.fileName;
                });
                const float cellWidth = 120.f;
                float avalibleWidth = ImGui::GetContentRegionAvail().x;
                int columnCount = std::max(1, static_cast<int>(avalibleWidth / cellWidth));
                if (ImGui::BeginTable("##TableGrid", columnCount, ImGuiTableFlags_SizingFixedFit)) {
                    for (int i = 0; i < columnCount; i++) {
                        ImGui::TableSetupColumn("Texture", ImGuiTableColumnFlags_WidthFixed, cellWidth);
                    }

                    for (const auto& asset : assets) {
                        ImGui::TableNextColumn();
                        ImGui::Image(assetManager.GetTexture(asset), {96.0f, 96.0f});
                        ImGui::TextWrapped("%s", asset.fileName.c_str());
                    }
                    ImGui::EndTable();
                }
            }

            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lua Components")) {
            mActiveTab = AssetTabs::LuaComponents;
            if (!mLoadError.empty()) {
                ImGui::TextColored({1.f, 0.35f, 0.35f, 1.f}, "%s", mLoadError.c_str());
            }

            const auto& components = scene.mRegistry.GetLuaComponents();
            if (components.empty()) {
                ImGui::TextDisabled("No lua components loaded.");
            } else {
                for (const auto& [name, schema] : components) {
                    if (ImGui::TreeNode(name.c_str())) {
                        ImGui::TextDisabled("%zu fields",schema.fields.size());

                        for (const auto& field : schema.fields) {
                            ImGui::BulletText("%s  (%s)", field.name.c_str(), FieldTypeName(field.type));
                        }

                        ImGui::TreePop();
                    }
                }
            }

            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Lua Systems")) {
            mActiveTab = AssetTabs::LuaSystems;
            if (!mSystemLoadError.empty()) {
                ImGui::TextColored(
                    {1.f, 0.35f, 0.35f, 1.f},
                    "%s",
                    mSystemLoadError.c_str()
                );
            }

            if (mLuaSystemAssets.empty()) {
                ImGui::TextDisabled("No Lua system scripts loaded.");
            } else {
                const auto activeSystems = scene.GetSystemNames();
                for (std::size_t i = 0; i < mLuaSystemAssets.size(); ++i) {
                    auto& systemAsset = mLuaSystemAssets[i];
                    const bool isActive = std::find(
                        activeSystems.begin(), activeSystems.end(), systemAsset.name
                    ) != activeSystems.end();

                    ImGui::PushID(static_cast<int>(i));
                    ImGui::Text("%s", systemAsset.name.c_str());
                    ImGui::SameLine();

                    if (isActive) {
                        ImGui::TextDisabled("Active");
                    } else if (ImGui::SmallButton("Add to Active")) {
                        if (!systemAsset.preparedInstance) {
                            auto result = luaContext.LoadLuaSystem(systemAsset.path);
                            if (result.system) {
                                systemAsset.preparedInstance = std::move(result.system);
                                mSystemLoadError.clear();
                            } else {
                                mSystemLoadError = result.error;
                            }
                        }

                        if (systemAsset.preparedInstance) {
                            scene.AddSystem(std::move(systemAsset.preparedInstance));
                        }
                    }

                    ImGui::PopID();
                }
            }

            ImGui::EndTabItem();
        }
        const bool addClicked = ImGui::TabItemButton("+", ImGuiTabItemFlags_Trailing);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("Add to selected tab");
        }

        if (addClicked) {
            switch (mActiveTab){
                case AssetTabs::Textures: {
                    std::filesystem::path path = projectManager.FileOpenDialogue();
                    if (!path.empty()) {
                        assetManager.ImportTexture(path);
                    }
                    break;
                }
                case AssetTabs::LuaComponents: {
                    std::filesystem::path path = projectManager.FileOpenDialogue();
                    if (!path.empty()) {
                        auto result = luaContext.LoadLuaComponent(path);
                        if (result.schema) {
                            if (scene.mRegistry.RegisterLuaComponent(result.schema.value(), mLoadError)) {
                                mLoadError.clear();
                            }
                        } else {
                            mLoadError = result.error;
                        }
                    }
                    break;
                }
                case AssetTabs::LuaSystems: {
                    std::filesystem::path path = projectManager.FileOpenDialogue();
                    if (!path.empty()) {
                        path = path.lexically_normal();
                        const auto existing = std::find_if(
                            mLuaSystemAssets.begin(), mLuaSystemAssets.end(),
                            [&path](const LuaSystemAsset& asset) {
                                return asset.path == path;
                            }
                        );

                        if (existing == mLuaSystemAssets.end()) {
                            auto result = luaContext.LoadLuaSystem(path);
                            if (result.system) {
                                LuaSystemAsset asset;
                                asset.path = path;
                                asset.name = path.filename().string();
                                asset.preparedInstance = std::move(result.system);
                                mLuaSystemAssets.push_back(std::move(asset));
                                std::sort(mLuaSystemAssets.begin(), mLuaSystemAssets.end(),
                                    [](const LuaSystemAsset& a, const LuaSystemAsset& b) {
                                        return a.name < b.name;
                                    }
                                );
                                mSystemLoadError.clear();
                            } else {
                                mSystemLoadError = result.error;
                            }
                        }
                    }
                    break;
                }
            }
        }
        ImGui::EndTabBar();
    }

    ImGui::End();
}
