#pragma once

#include <entt/entt.hpp>
#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/System.h"
#include "Core/Renderer.h"

namespace RUM{
    class Scene {
    public:
        Scene(Renderer& renderer);

        void Update(float dt);
        void Render();
        Registry mRegistry;

    private:
        std::vector<std::unique_ptr<System>> mSystems;
        Renderer& renderer;
        friend class Widget;
    };
}