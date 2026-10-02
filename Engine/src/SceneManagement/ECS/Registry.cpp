#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/Entity.h"

#include "SceneManagement/ECS/Components.h"

#include "Core/Logger.h"

using namespace RUM;

Entity Registry::CreateEntity(std::string name) {
    Entity entity = Entity(mRegistry.create(), this);
    entity.AddComponent<TagComponent>(name);
    return entity;
}

void Registry::Destroy(Entity entity) {
    if (entity.mRegistryHandle != this) {
        return;
    }
    mRegistry.destroy(entity.GetHandle());
}

void Registry::AddComponent(Entity entity, std::string name) {
    ComponentInfo* component = FindComponentByName(name);
    if (!component) {
        return;
    }
    if (!component->has(entity)) {
        component->add(entity);
    }
}

entt::runtime_view Registry::GetRuntimeView(std::span<std::string> components) {
    entt::runtime_view view{};
    
    for (const auto& component : components) {
        auto id = FindComponentIDByName(component);
        if (!id) {
            Logger::Log(Logger::ERROR, "Unknown component called: {}, Skipping", component);
            continue;
        }

        auto* storage = mRegistry.storage(*id);
        if (!storage){
            Logger::Log(Logger::ERROR, "No storage registered for: {}, Skipping", component);
            continue;
        }
        view.iterate(*storage);
    }
    return view;
}