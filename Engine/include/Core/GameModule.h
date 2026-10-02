#pragma once

#include "Core/GameModuleAPI.h"

namespace RUM {
    class GameModule{
    public:

        GameModule();
        ~GameModule();

        GameModule(const GameModule&) = delete;
        GameModule& operator=(const GameModule&) = delete;

        bool Load(const std::filesystem::path& sourcePath);
        void Update(float dt);
        void Unload();

    private:
        static void Log(void* context, const char* message);

        Module::EngineAPI mEngineApi{};
        Module::GameModuleAPI const* mApi = nullptr;
        void* mLibrary = nullptr;
        void* mInstance = nullptr;
        std::filesystem::path mLoadedCopy;
    };
}