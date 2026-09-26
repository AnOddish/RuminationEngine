#pragma once

#include <entt/entt.hpp>

namespace RUM{
    class Registry{
    public:
        entt::entity CreateEntity() {
            return mRegistry.create();
        }

        void Destroy(entt::entity entity) {
            mRegistry.destroy(entity);
        } 

        template <typename Component, typename... Args>
        Component& AddComponent(entt::entity entity, Args... args) {
            return mRegistry.emplace<Component>(entity, std::forward<Args>(args)...);
        }

        template <typename... Components>
        auto GetView(){
            return mRegistry.view<Components...>();
        }
        
        bool IsValid(entt::entity entity) {
            return mRegistry.valid(entity);
        }

        template <typename... Components>
        auto Get(entt::entity entity) {
            return mRegistry.get<Components...>(entity);
        }

        template <typename Component>
        Component& Patch(entt::entity entity) {
            return mRegistry.patch<Component>(entity);
        }

        private:
        entt::registry mRegistry; 
    };
}