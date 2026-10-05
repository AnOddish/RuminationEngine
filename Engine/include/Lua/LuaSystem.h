#pragma once

#include "SceneManagement/ECS/System.h"

#include <sol/sol.hpp>

namespace RUM{
    class LuaSystem : public System{
    public:
        LuaSystem(std::string name, std::optional<sol::protected_function> update, std::optional<sol::protected_function> fixedUpdate, std::vector<std::string> requiredComponents);
        void Update(Registry& registry, float dt) override;
        void FixedUpdate(Registry& registry, float fixedDt) override;
        bool HasUpdate() const override { return mUpdateFunction.has_value(); }
        bool HasFixedUpdate() const override { return mFixedUpdateFunction.has_value(); }

    private:
        std::optional<sol::protected_function> mUpdateFunction;
        std::optional<sol::protected_function> mFixedUpdateFunction;
    };
}
