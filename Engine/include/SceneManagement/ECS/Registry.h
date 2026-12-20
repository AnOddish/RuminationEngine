#pragma once

#include <entt/entt.hpp>

#include "Lua/LuaComponentData.h"
#include <optional>

namespace RUM{

    class Entity;

    struct ComponentInfo{
        std::string name;

        std::function<void(Entity&)> add;
        std::function<bool(Entity&)> has;
        std::function<void(Entity&)> remove;
        std::function<entt::meta_any(Entity&)> get;
    };

    class Registry{
    public:
        Entity CreateEntity(std::string name);

        void Destroy(Entity entity);

        template <typename Component, typename... Args>
        Component& AddComponent(entt::entity entity, Args... args) {
            return mRegistry.emplace<Component>(entity, std::forward<Args>(args)...);
        }

        void AddComponent(Entity entity, std::string name);

        template <typename... Components>
        auto GetView(){
            return mRegistry.view<Components...>();
        }
        
        bool IsValid(entt::entity entity) {
            return mRegistry.valid(entity);
        }

        template <typename Component>
        Component& Get(entt::entity entity) {
            return mRegistry.get<Component>(entity);
        }

        template <typename... Components>
        bool Has(entt::entity entity) {
            return mRegistry.all_of<Components...>(entity);
        }

        template <typename Component>
        void Remove(entt::entity entity) {
            mRegistry.remove<Component>(entity);
        }

        template <typename Component, typename Func>
        Component& Patch(entt::entity entity, Func&& edit) {
            return mRegistry.patch<Component>(entity, std::forward<Func>(edit));
        }

        template <typename Component>
        void RegisterComponent(const std::string& name);

        bool RegisterLuaComponent(LuaComponentSchema schema, std::string& error);

        LuaComponentSchema* GetLuaComponentSchema(std::string name) {
            auto it = mLuaComponents.find(name);
            return it == mLuaComponents.end() ? nullptr : &it->second;
        }

        LuaComponentData* GetLuaComponentData(entt::entity entity, std::string componentName) {
            if (!mRegistry.valid(entity)) {
                return nullptr;
            }

            const auto* schema = GetLuaComponentSchema(componentName);
            if (!schema) {
                return nullptr;
            }

            auto& storage = mRegistry.storage<LuaComponentData>(schema->storageID);
            if (!storage.contains(entity)) {
                return nullptr;
            }

            return &storage.get(entity);
        }

        void RemoveLuaComponent(Entity entity, const std::string& name);

        ComponentInfo* GetComponentInfo(entt::id_type id) {
            auto it = mComponents.find(id);

            if (it == mComponents.end()) {
                return nullptr;
            }

            return &it->second;
        }

        auto& GetRegisteredComponents() {
            return mComponents;
        }

        std::unordered_map<std::string, LuaComponentSchema>& GetLuaComponents() {
            return mLuaComponents;
        }

        entt::runtime_view GetRuntimeView(std::span<std::string> components);


        std::vector<std::filesystem::path>& GetLuaPaths(){
            return mLuaComponentPaths;
        }

        entt::registry mRegistry; 
    private:
        void MarkPhysicsBodyDirty(entt::registry& registry, entt::entity entity);
        void MarkPhysicsTransformDirty(entt::registry& registry, entt::entity entity);
        void MarkPhysicsVelocityDirty(entt::registry& registry, entt::entity entity);


        ComponentInfo* FindComponentByName(std::string& name) {
            for (auto& [id, info] : mComponents) {
                if (info.name == name) {
                    return &info;
                }
            }
            return nullptr;
        }

        std::optional<entt::id_type> FindComponentIDByName(const std::string& name) {
            for (const auto& [id, info] : mComponents){
                if (info.name == name){
                    return id;
                }
            }
            return std::nullopt;
        }

        std::unordered_map<entt::id_type, ComponentInfo> mComponents;
        std::unordered_map<std::string, LuaComponentSchema> mLuaComponents;
        std::vector<std::filesystem::path> mLuaComponentPaths;
        friend class Entity;
        friend class Scene;
    };
}