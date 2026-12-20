#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/Entity.h"

#include "SceneManagement/ECS/Components.h"
#include "Physics/PhysicsComponents.h"

#include "Core/Logger.h"
#include "Core/ServiceLocator.h"
#include "Core/ProjectManager.h"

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
    /// these could be either way round idk whats best
    ComponentInfo* coreComponent = FindComponentByName(name);
    if (coreComponent && !coreComponent->has(entity)) {
        coreComponent->add(entity);
        return;
    }

    auto schemaIt = mLuaComponents.find(name);
    if (schemaIt != mLuaComponents.end()){
        const auto& schema = schemaIt->second;
        auto& storage = mRegistry.storage<LuaComponentData>(schema.storageID);

        if (!storage.contains(entity.GetHandle())) {
            LuaComponentData data;
            for (const auto& field : schema.fields) {
                data.fields.emplace(field.name, field.defaultValue);
            }
            storage.emplace(entity.GetHandle(), std::move(data));
        }
    }
}

entt::runtime_view Registry::GetRuntimeView(std::span<std::string> components) {
    entt::runtime_view view{};
    
    for (const auto& component : components) {
        auto id = FindComponentIDByName(component);
        if (!id) {
            auto luaIt = mLuaComponents.find(component);
            if (luaIt != mLuaComponents.end()){
                id = luaIt->second.storageID;
            }
        }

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

bool Registry::RegisterLuaComponent(LuaComponentSchema schema, std::string& error){
    if (schema.name.empty()) {
        error = "Lua component needs a name";
        return false;
    }

    if (FindComponentByName(schema.name) || mLuaComponents.find(schema.name) != mLuaComponents.end()) {
        error = "Component already registered: " + schema.name;
        return false;
    }

    const std::string idName = "lua.component:" + schema.name;
    const auto id = entt::hashed_string::value(idName.c_str());

    // Native registrations create their pools too, so this catches ID collisions.
    if (mRegistry.storage(id) != nullptr) {
        error = "Component storage ID collision: " + schema.name;
        return false;
    }

    std::filesystem::path absolutePath = std::filesystem::weakly_canonical(schema.path);
    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::filesystem::path localPath = absolutePath;
    if (projectManager.GetProjectPath() != std::filesystem::path{}) {
        auto componentsRoot = std::filesystem::weakly_canonical(projectManager.GetProjectPath() / "components");
        localPath = absolutePath.lexically_relative(componentsRoot);
    }

    schema.storageID = id;
    mRegistry.storage<LuaComponentData>(id);
    mLuaComponentPaths.push_back(localPath.string());
    std::cout << localPath << std::endl;
    mLuaComponents.emplace(schema.name, std::move(schema));
    return true;
}

void Registry::RemoveLuaComponent(Entity entity, const std::string& name) {
    if (entity.mRegistryHandle != this || !entity.IsValid()) {
        return;
    }

    auto it = mLuaComponents.find(name);
    if (it == mLuaComponents.end()) {
        return;
    }

    auto& storage = mRegistry.storage<LuaComponentData>(it->second.storageID);
    storage.remove(entity.GetHandle());
}

void Registry::MarkPhysicsBodyDirty(entt::registry& registry, entt::entity entity) {
    if (!registry.all_of<PhysicsBodyDirty>(entity)) {
        registry.emplace<PhysicsBodyDirty>(entity);
    }
}

void Registry::MarkPhysicsTransformDirty(entt::registry& registry, entt::entity entity) {
    if (!registry.all_of<PhysicsTransformDirty>(entity)) {
        registry.emplace<PhysicsTransformDirty>(entity);
    }
}

void Registry::MarkPhysicsVelocityDirty(entt::registry& registry, entt::entity entity) {
    if (!registry.all_of<PhysicsVelocityDirty>(entity)) {
        registry.emplace<PhysicsVelocityDirty>(entity);
    }
}