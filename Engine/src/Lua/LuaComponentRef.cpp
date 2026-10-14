#include "Lua/LuaComponentRef.h"

#include "Physics/PhysicsComponents.h"

using namespace RUM;

LuaComponentRef::LuaComponentRef(Entity entity, std::string componentName) : mEntity(entity), mComponentName(componentName){

}

LuaGetResult LuaComponentRef::Get(sol::this_state lua, std::string field) {

    if (const auto* schema = mEntity.GetLuaComponentSchema(mComponentName)) {
        const auto* data = mEntity.GetLuaComponentData(mComponentName);

        if (!data){
            return {std::nullopt, "Entity does not have component: " + mComponentName};
        }

        const auto value = data->fields.find(field);
        if (value == data->fields.end()){
            return {std::nullopt, "Unkown field: " + field};
        }

        return {value->second, {}};
    }

    entt::meta_any component = mEntity.GetComponentMeta(mComponentName);
    
    if (!component) {
        return {std::nullopt, "Entity does not have component" + mComponentName};
    }

    entt::meta_data fieldData = ResolveField(component, field);

    if (!fieldData) {
        return {
            std::nullopt,
            "Unknown field '" + field + "' on component: " + mComponentName
        };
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

    if (value.type() == entt::resolve<std::string>())
        return {value.cast<std::string>(), {}};

    return {std::nullopt, "This field type is not supported in Lua"};
}

bool LuaComponentRef::Set(std::string field, const FieldType& newValue, std::string& error) {
    if (const auto* schema = mEntity.GetLuaComponentSchema(mComponentName)) {
        auto* data = mEntity.GetLuaComponentData(mComponentName);

        if (!data){
            error = "Entity does not have component: " + mComponentName;
            return false;
        }

        const LuaFieldDefinition* definition = nullptr;
        for (const auto& item : schema->fields) {
            if (item.name == field) {
                definition = &item;
                break;
            }
        }

        if (!definition) {
            error = "Unknown field '" + field + "' on component: " + mComponentName;
            return false;
        }

        LuaFieldValue valueToStore;

        switch (definition->type) {
        case LuaFieldType::Boolean:
            if (const auto* value = std::get_if<bool>(&newValue)) {
                valueToStore = *value;
            } else {
                error = "Field '" + field + "' expects a boolean";
                return false;
            }
            break;

        case LuaFieldType::Number:
            if (const auto* value = std::get_if<float>(&newValue)) {
                valueToStore = *value;
            } else if (const auto* value = std::get_if<int>(&newValue)) {
                valueToStore = static_cast<float>(*value);
            } else {
                error = "Field '" + field + "' expects a number";
                return false;
            }
            break;

        case LuaFieldType::Vec2:
            if (const auto* value = std::get_if<glm::vec2>(&newValue)) {
                valueToStore = *value;
            } else {
                error = "Field '" + field + "' expects a Vec2";
                return false;
            }
            break;

        case LuaFieldType::String:
            if (const auto* value = std::get_if<std::string>(&newValue)) {
                valueToStore = *value;
            } else {
                error = "Field '" + field + "' expects a string";
                return false;
            }
            break;
        }

        data->fields.insert_or_assign(field, std::move(valueToStore));
        return true;
    }

    entt::meta_any component = mEntity.GetComponentMeta(mComponentName);

    if (!component) {
        error = "Entity does not have component: " + mComponentName;
        return false;
    }

    entt::meta_data fieldData = ResolveField(component, field);

    if (!fieldData) {
        error = "Unknown field '" + field + "' on component: " + mComponentName;
        return false;
    }   
    bool set = std::visit([&](const auto& value) {
            return fieldData.set(component, value);
        },
        newValue
    );

    if (!set) {
        error = "Value type does not match the component field";
    } else {
        // trigger physics call backs
        if (component.type() == entt::resolve<TransformComponent>()) {
            mEntity.Patch<TransformComponent>([](auto&) {});
        } else if (component.type() == entt::resolve<RigidbodyComponent>()) {
            mEntity.Patch<RigidbodyComponent>([](auto&) {});
        } else if (component.type() == entt::resolve<ColliderComponent>()) {
            mEntity.Patch<ColliderComponent>([](auto&) {});
        } else if (component.type() == entt::resolve<VelocityComponent>()) {
            mEntity.Patch<VelocityComponent>([](auto&) {});
        }
    }

    return set;
}

entt::meta_data LuaComponentRef::ResolveField(entt::meta_any component, std::string fieldName) {
    auto id = entt::hashed_string::value(fieldName.c_str());
    return component.type().data(id);
}