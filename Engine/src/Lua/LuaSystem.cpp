#include "Lua/LuaSystem.h"

#include "SceneManagement/ECS/Entity.h"
#include "Core/Logger.h"

using namespace RUM;

LuaSystem::LuaSystem(std::string name, std::optional<sol::protected_function> update, std::optional<sol::protected_function> fixedUpdate,std::vector<std::string> requiredComponents) {
    mName = name;
    mUpdateFunction = std::move(update);
    mFixedUpdateFunction = std::move(fixedUpdate);
    mRequiredComponents = std::move(requiredComponents);
}

void LuaSystem::Update(Registry& registry,float dt){
    if (!mUpdateFunction) return;

    auto view = registry.GetRuntimeView(mRequiredComponents);

    for (auto& entity : view) {
        Entity currentEntity {entity, &registry};
        sol::protected_function_result result = (*mUpdateFunction)(currentEntity, dt);

        if (!result.valid()){
            sol::error error = result;
            Logger::Log(Logger::ERROR,"{}", error.what());
        }
    }
}

void LuaSystem::FixedUpdate(Registry& registry,float fixedDt) {
    if (!mFixedUpdateFunction) return;

    auto view = registry.GetRuntimeView(mRequiredComponents);

    for (auto& entity : view) {
        Entity currentEntity {entity, &registry};
        sol::protected_function_result result = (*mFixedUpdateFunction)(currentEntity, fixedDt);

        if (!result.valid()){
            sol::error error = result;
            Logger::Log(Logger::ERROR,"{}", error.what());
        }
    }
}
