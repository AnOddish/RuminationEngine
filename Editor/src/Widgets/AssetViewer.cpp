#include "Widgets/AssetViewer.h"

#include <Core/AssetManager.h>
#include <Core/ServiceLocator.h>
#include <Lua/LuaContext.h>
#include <SceneManagement/Scene.h>

void AssetViewer::OnImGuiRender() {
    auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
    ImGui::Begin("Asset Manager");
    auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
    if (ImGui::Button("Import new asset")) {
        std::filesystem::path path = projectManager.FileOpenDialogue();
        assetManager.ImportTexture(path);
    }
    ImGui::SameLine();
    if (ImGui::Button("Load new component")){
        std::filesystem::path path = projectManager.FileOpenDialogue();
        auto result = RUM::ServiceLocator::Get<RUM::LuaContext>().LoadLuaComponent(path);
        if (result.schema) {
            auto& registry = RUM::ServiceLocator::Get<RUM::Scene>().mRegistry;
            registry.RegisterLuaComponent(result.schema.value(), mLoadError);
        } else {
            mLoadError = result.error;
        }

    }
    if (!mLoadError.empty()) {
        ImGui::TextColored({1.f, 0.35f, 0.35f, 1.f}, mLoadError.c_str());
    }

    for (auto& asset : assetManager.GetAssetIDs()) {
        ImGui::Image(assetManager.GetTexture(asset), {100, 100});
        ImGui::Text(asset.fileName.c_str());
    }
    ImGui::End();
}