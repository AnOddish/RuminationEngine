#include "Widgets/AssetViewer.h"

#include <Core/AssetManager.h>
#include <Core/ServiceLocator.h>

void AssetViewer::OnImGuiRender() {
    auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
    ImGui::Begin("Asset Manager");
    auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
    if (ImGui::Button("Import new asset")) {
        std::filesystem::path path = projectManager.FileOpenDialogue();
        assetManager.ImportTexture(path);
    }
    for (auto& asset : assetManager.GetAssetIDs()) {
        ImGui::Image(assetManager.GetTexture(asset), {100, 100});
        ImGui::Text(asset.fileName.c_str());
    }
    ImGui::End();
}