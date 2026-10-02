#pragma once

#include "SceneManagement/ECS/Registry.h"

namespace RUM {
    class System {
    public:
        virtual ~System() = default;

        virtual void Update(Registry& registry, float dt) = 0;

        // this is only used in the editor
        std::string mName;
    };
}