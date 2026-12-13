#include "SceneManagement/SceneManager.h"

using namespace RUM;

void SceneManager::CreateScene(const std::string& name){ 
    mScenes.emplace(name, std::make_unique<Scene>(name));
}
