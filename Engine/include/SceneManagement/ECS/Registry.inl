#pragma once

namespace RUM{
template<typename Component>
    void Registry::RegisterComponent(const std::string& name)
    {
        const entt::id_type id = entt::type_hash<Component>::value();

        ComponentInfo info{
            .name = name,

            .add = [](Entity& entity) {
                entity.AddComponent<Component>();
            },

            .has = [](Entity& entity) {
                return entity.Has<Component>();
            },

            .remove = [](Entity& entity) {
                entity.Remove<Component>();
            },

            .get = [](Entity& entity) -> entt::meta_any {
                if (!entity.Has<Component>()) {
                    return {};
                }

                return entt::forward_as_meta(
                    entity.Get<Component>()
                );
            }
        };

        mComponents.insert_or_assign(id, std::move(info));
    }
}