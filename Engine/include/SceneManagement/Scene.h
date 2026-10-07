#pragma once

#include <entt/entt.hpp>
#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/System.h"

#include "SceneManagement/Systems/RendererSystem.h"

namespace RUM{
    struct SystemInfo {
        std::string name;
        std::vector<std::string> requiredComponents;
        bool hasUpdate = false;
        bool hasFixedUpdate = false;
    };

    class Scene {
    public:
        Scene();

        void AddSystem(std::unique_ptr<System> system){
            mSystems.push_back(std::move(system));
        }

        void Update(float dt);
        void Render();
        Registry mRegistry;

        std::vector<std::string> GetSystemNames();
        std::vector<SystemInfo> GetSystemInfo() const;

    private:
        RendererSystem renderer;
        std::vector<std::unique_ptr<System>> mSystems;
        float mFixedAccumulator = 0.f;
        static constexpr float FixedDt = 1.f / 60.f;

        friend class Widget;
    };
}
