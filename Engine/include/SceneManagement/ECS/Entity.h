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
            if (!mRegistryHandle || !IsValid()) {
                return;
            }
            
            mRegistryHandle->AddComponent(*this, std::move(name));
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

        template <typename Component, typename Func>
        void Patch(Func&& func) {
            mRegistryHandle->Patch<Component>(mEntityHandle, std::forward<Func>(func));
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

        LuaComponentSchema* GetLuaComponentSchema(const std::string& name) {
            return mRegistryHandle
                ? mRegistryHandle->GetLuaComponentSchema(name)
                : nullptr;
        }

        LuaComponentData* GetLuaComponentData(const std::string& name) {
            return mRegistryHandle
                ? mRegistryHandle->GetLuaComponentData(mEntityHandle, name)
                : nullptr;
        }
        
    private:
        entt::entity mEntityHandle;
        Registry* mRegistryHandle;

        friend class Registry;
    };
}

// forces the registry register components function to be compiled after entity exists
#include "SceneManagement/ECS/Registry.inl"