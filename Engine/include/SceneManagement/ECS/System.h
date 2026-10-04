#pragma once

#include "SceneManagement/ECS/Registry.h"

#include <string>
#include <vector>

namespace RUM {
    class System {
    public:
        virtual ~System() = default;

        virtual void Update(Registry& registry, float dt) = 0;

        const std::vector<std::string>& GetRequiredComponents() const {
            return mRequiredComponents;
        }

        // this is only used in the editor
        std::string mName;

    protected:
        std::vector<std::string> mRequiredComponents;
    };
}
