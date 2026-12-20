#pragma once

namespace RUM{
    using LuaFieldValue = std::variant<bool, int, float, glm::vec2, std::string>;

    enum class LuaFieldType{
        Boolean,
        Number,
        Vec2,
        String
    };

    struct LuaFieldDefinition{
        std::string name;
        LuaFieldType type;
        LuaFieldValue defaultValue;
    };

    struct LuaComponentSchema{
        std::string name;
        std::filesystem::path path;
        entt::id_type storageID;
        std::vector<LuaFieldDefinition> fields;
    };

    struct LuaComponentData{
        std::unordered_map<std::string, LuaFieldValue> fields;
    };
}