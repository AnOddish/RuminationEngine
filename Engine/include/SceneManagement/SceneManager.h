#pragma once
#include "SceneManagement/Scene.h"


namespace RUM{
    class SceneManager{
    public:
        void SaveSceneManifest();
        void LoadSceneManifest();
        
        void CreateScene(const std::string& name);
        void LoadScene(const std::filesystem::path& path);

        void SetActiveScene(const std::string& name){
            auto it = mScenes.find(name);
            if (it != mScenes.end()){
                mScene = it;
            }
        }

        std::vector<std::string> GetSceneNames(){
            std::vector<std::string> names;
            for (const auto& name : mScenes){
                names.push_back(name.first);
            }
            return names;
        }

        Scene* GetCurrentScene() {
            return mScene->second.get();
        }

        const std::string& GetSceneName() const {
            return mScene->first;
        }

        void Clear() {
            mScenes.clear();
            mScene = mScenes.end();
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<Scene>> mScenes;

        std::unordered_map<std::string, std::unique_ptr<Scene>>::iterator mScene;
    };
}