#include "SceneManagement/SceneManager.h"

#include <nlohmann/json.hpp>
#include <fstream>

#include "Core/ServiceLocator.h"
#include "Core/ProjectManager.h"

using namespace RUM;

void SceneManager::SaveSceneManifest() {
    using json = nlohmann::json;
    auto array = json::array();
    for (auto& scene : mScenes){
        scene.second->Save();
        array.push_back(scene.first + ".json");
    }

    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::ofstream fileOut{projectManager.GetProjectPath() / "scenes/manifest.json"};
    fileOut << array.dump(4);
    fileOut.close();
}

void SceneManager::LoadSceneManifest(){
    using json = nlohmann::json;
    auto& projectManager = ServiceLocator::Get<ProjectManager>();

    std::ifstream fileIn{projectManager.GetProjectPath() / "scenes/manifest.json"};
    if (!fileIn){
        fileIn.close();
        return;
    }
    json manifest = json::parse(fileIn); 
    fileIn.close();

    for (auto& scene : manifest){
        auto path = projectManager.GetProjectPath() / "scenes" / scene;
        LoadScene(path);
    }
}

void SceneManager::LoadScene(const std::filesystem::path& path){
    std::unique_ptr<Scene> newScene = std::make_unique<Scene>("");
    newScene->Load(path);
    auto name = newScene->GetName();
    mScenes.insert(std::make_pair(name, std::move(newScene)));
}

void SceneManager::CreateScene(const std::string& name){ 
    mScenes.emplace(name, std::make_unique<Scene>(name));
}
