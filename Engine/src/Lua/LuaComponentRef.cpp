#include "Lua/LuaComponentRef.h"

using namespace RUM;

LuaComponentRef::LuaComponentRef(Entity entity, std::string componentName) : mEntity(entity), mComponentName(componentName){

}

LuaGetResult LuaComponentRef::Get(sol::this_state lua, std::string field) {
    entt::meta_any component = mEntity.GetComponentMeta(mComponentName);
    entt::meta_data fieldData = ResolveField(component, field);

    if (!fieldData) {
        return {std::nullopt, "Unknown component"};
    }

    entt::meta_any value = fieldData.get(component);

    if (value.type() == entt::resolve<bool>())
        return {value.cast<bool>(), {}};

    if (value.type() == entt::resolve<int>())
        return {value.cast<int>(), {}};

    if (value.type() == entt::resolve<float>())
        return {value.cast<float>(), {}};

    if (value.type() == entt::resolve<glm::vec2>())
        return {value.cast<glm::vec2>(), {}};

    return {std::nullopt, "This field type is not supported in Lua"};
}

bool LuaComponentRef::Set(std::string field, const FieldType& newValue, std::string& error) {
    entt::meta_any component = mEntity.GetComponentMeta(mComponentName);
    entt::meta_data fieldData = ResolveField(component, field);

    if (!fieldData) {
        error = "Unknown component";
        return false;
    }
    bool set = std::visit([&](const auto& value) {
            return fieldData.set(component, value);
        },
        newValue
    );

    if (!set) {
        error = "Value type does not match the component field";
    }

    return set;
}

entt::meta_data LuaComponentRef::ResolveField(entt::meta_any component, std::string fieldName) {
    auto id = entt::hashed_string::value(fieldName.c_str());
    return component.type().data(id);
}