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


        template <typename Component>
        Component& Patch(entt::entity entity) {
            return mRegistry.patch<Component>(entity);
        }

        template <typename Component>
        void RegisterComponent(const std::string& name);

        ComponentInfo* GetComponentInfo(entt::id_type id) {
            auto it = mComponents.find(id);

            if (it == mComponents.end()) {
                return nullptr;
            }

            return &it->second;
        }

        const auto& GetRegisteredComponents() const {
            return mComponents;
        }

        entt::runtime_view GetRuntimeView(std::span<std::string> components);

    entt::registry mRegistry; 
    private:
        ComponentInfo* FindComponentByName(const std::string& name) {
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
        friend class Entity;
    };
}