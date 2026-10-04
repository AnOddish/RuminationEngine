#include "Lua/LuaSystem.h"

#include "SceneManagement/ECS/Entity.h"
#include "Core/Logger.h"

using namespace RUM;

LuaSystem::LuaSystem(std::string name, sol::protected_function function, std::vector<std::string> requiredComponents) {
    mName = name;
    mUpdateFunction = std::move(function);
    mRequiredComponents = std::move(requiredComponents);
}

void LuaSystem::Update(Registry& registry,float dt){
    auto view = registry.GetRuntimeView(mRequiredComponents);

    for (auto& entity : view) {
        Entity currentEntity {entity, &registry};
        sol::protected_function_result result = mUpdateFunction(currentEntity, dt);

        if (!result.valid()){
            sol::error error = result;
            Logger::Log(Logger::ERROR,"{}", error.what());
        }
    }
}
