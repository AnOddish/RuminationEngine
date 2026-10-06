#pragma once

#include "Physics/PhysicsComponents.h"

#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/ECS/Registry.h"

#include <box2d/box2d.h>

namespace RUM{
    class PhysicsService{
    public:
        PhysicsService();
        ~PhysicsService();

        void UpdateBodies(Registry& registry);

        
        const b2BodyId GetBody(entt::entity entity) const {
            return mBodies.at(entity);
        }

        b2WorldId GetWorld() const {
            return mWorld;
        }
    private:
        void CreateBody(entt::entity entity, const TransformComponent& transform, const RigidbodyComponent& rigidbody, const ColliderComponent& collider);
        void CreateColliderShape(b2BodyId body, const ColliderComponent& collider);

        b2WorldId mWorld = b2_nullWorldId;
        std::unordered_map<entt::entity, b2BodyId> mBodies;
    };
}