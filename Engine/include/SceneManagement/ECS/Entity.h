#pragma once

#include <entt/entt.hpp>

#include "SceneManagement/ECS/Registry.h"
#include "SceneManagement/ECS/Components.h"

namespace RUM{
    class Entity{
    public:
        Entity(entt::entity handle, Registry* registry) : mEntityHandle(handle), mRegistryHandle(registry) {}

        template <typename Component, typename... Args>
        Component& AddComponent(Args... args){
            return mRegistryHandle->AddComponent<Component>(mEntityHandle, std::forward<Args>(args)...);
        }

        void AddComponent(std::string name){
            ComponentInfo* component = mRegistryHandle->FindComponentByName(name);
            if (!component) {
                return;
            }
            if (!component->has(*this)) {
                component->add(*this);
            }
        }

        template <typename Component>
        Component& Get() {
            return mRegistryHandle->Get<Component>(mEntityHandle);
        }

        template <typename... Components>
        bool Has() {
            return mRegistryHandle->Has<Components...>(mEntityHandle);
        }

        template <typename Component>
        void Remove() {
            mRegistryHandle->Remove<Component>(mEntityHandle);
        }

        bool IsValid() {
            return mRegistryHandle->IsValid(mEntityHandle);
        }

        entt::entity GetHandle() const {
            return mEntityHandle;
        }

        entt::meta_any GetComponentMeta(std::string name) {
            if (!IsValid()) {
                return{};
            }

            ComponentInfo* info = mRegistryHandle->FindComponentByName(name);
            if (!info || !info->has(*this)) {
                return {};
            }

            return info->get(*this);
        }
        
    private:
        entt::entity mEntityHandle;
        Registry* mRegistryHandle;

        friend class Registry;
    };
}

// forces the registry register components function to be compiled after entity exists
#include "SceneManagement/ECS/Registry.inl"