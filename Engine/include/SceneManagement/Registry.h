#pragma once

#include <entt/entt.hpp>

#include <unordered_map>

namespace RUM{

    struct ComponentInfo{
        std::string name;

        std::function<void(entt::registry&, entt::entity)> add;
        std::function<bool(entt::registry&, entt::entity)> has;
        std::function<void(entt::registry&, entt::entity)> remove;
        std::function<entt::meta_any(entt::registry&, entt::entity)> get;
    };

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

        void AddComponent(entt::entity entity, std::string name) {
            ComponentInfo* component = FindComponentByName(name);
            if (!component) {
                return;
            }
            if (!component->has(mRegistry, entity)) {
                component->add(mRegistry, entity);
            }
        }

        template <typename... Components>
        auto GetView(){
            return mRegistry.view<Components...>();
        }
        
        bool IsValid(entt::entity entity) {
            return mRegistry.valid(entity);
        }

        template <typename Component>
        auto Get(entt::entity entity) {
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
        void RegisterComponent(const std::string& name) {
            entt::id_type id = entt::type_hash<Component>::value();
            ComponentInfo info {
                .name = name,
                .add = [](entt::registry& registry, entt::entity entity) {
                    registry.emplace<Component>(entity);
                },
                .has = [](entt::registry& registry, entt::entity entity) {
                    return registry.all_of<Component>(entity);
                },
                .remove = [](entt::registry& registry, entt::entity entity) {
                    registry.remove<Component>(entity);
                },

                .get = [](entt::registry& registry, entt::entity entity) -> entt::meta_any {
                    if (!registry.all_of<Component>(entity)) {
                        return {};
                    }

                    return entt::forward_as_meta(
                        registry.get<Component>(entity)
                    );
                }
            };
            mComponents.insert_or_assign(id, std::move(info));
        }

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


        std::unordered_map<entt::id_type, ComponentInfo> mComponents;
    };
}