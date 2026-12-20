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
                mScene = it->second.get();
            }
        }

        Scene* GetCurrentScene() const {
            return mScene;
        }

        void Clear() {
            mScenes.clear();
            mScene = nullptr;
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<Scene>> mScenes;

        Scene* mScene = nullptr;
    };
}