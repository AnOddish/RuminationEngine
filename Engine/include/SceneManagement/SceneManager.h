#pragma once
#include "SceneManagement/Scene.h"


namespace RUM{
    class SceneManager{
    public:
        void CreateScene(const std::string& name);

        void LoadScene(const std::filesystem::path& path);

        /// should probably change
        void SetActiveScene(const std::string& name){
            mScene = mScenes[name].get();
        }

        Scene* GetCurrentScene() const {
            return mScene;
        }

    private:
        std::unordered_map<std::string, std::unique_ptr<Scene>> mScenes;

        Scene* mScene = nullptr;
    };
}