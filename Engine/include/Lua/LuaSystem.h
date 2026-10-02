#pragma once

#include "SceneManagement/ECS/System.h"

#include <sol/sol.hpp>

namespace RUM{
    class LuaSystem : public System{
    public:
        LuaSystem(std::string name, sol::protected_function function, std::vector<std::string> requiredComponents);
        void Update(Registry& registry, float dt) override;

    private:
        std::vector<std::string> mRequiredComponents;
        sol::protected_function mUpdateFunction;
    };
}