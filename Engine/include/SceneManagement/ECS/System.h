#pragma once

#include "SceneManagement/ECS/Registry.h"

#include <string>
#include <vector>

namespace RUM {
    class System {
    public:
        virtual ~System() = default;

        virtual void Update(Registry& registry, float dt) {}
        
        virtual void FixedUpdate(Registry& registry, float fixedDt) {}

        virtual bool HasUpdate() const { return false; }

        virtual bool HasFixedUpdate() const { return false; }

        const std::vector<std::string>& GetRequiredComponents() const {
            return mRequiredComponents;
        }

        // this is only used in the editor
        std::string mName;

    protected:
        std::vector<std::string> mRequiredComponents;
    };
}
