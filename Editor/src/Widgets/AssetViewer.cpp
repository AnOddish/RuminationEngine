#include "Widgets/AssetViewer.h"

#include <Core/AssetManager.h>

AssetViewer::AssetViewer(RUM::ProjectManager& projectManager) : projectManager(projectManager){

}

void AssetViewer::OnImGuiRender() {
    ImGui::Begin("Asset Manager");
    if (ImGui::Button("Import new asset")) {
        std::filesystem::path path = projectManager.FileOpenDialogue();
        RUM::AssetManager::ImportTexture(path);
    }
    for (auto& asset : RUM::AssetManager::GetAssetIDs()) {
        ImGui::Image(RUM::AssetManager::GetTexture(asset), {100, 100});
        ImGui::Text(asset.fileName.c_str());
    }
    ImGui::End();
}