#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/Entity.h"

#include "SceneManagement/ECS/Components.h"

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