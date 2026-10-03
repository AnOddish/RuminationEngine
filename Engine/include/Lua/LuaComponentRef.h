#pragma once

#include <variant>
#include <optional>

#include "SceneManagement/ECS/Entity.h"

namespace RUM{
    using FieldType = std::variant<bool, int, float, glm::vec2, std::string>;

    struct LuaGetResult{
        std::optional<FieldType> data;
        std::string error;
    };

    class LuaComponentRef{
    public:
        LuaComponentRef(Entity entity, std::string componentName);

        LuaGetResult Get(sol::this_state lua, std::string field);

        bool Set(std::string field, const FieldType& newValue, std::string& error);

    private:
        entt::meta_data ResolveField(entt::meta_any component, std::string fieldName);

        Entity mEntity;
        std::string mComponentName;
    };
}