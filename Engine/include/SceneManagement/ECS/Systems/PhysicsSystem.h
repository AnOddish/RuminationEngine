#pragma once

#include "SceneManagement/ECS/System.h"
#include "SceneManagement/ECS/Entity.h"
#include "SceneManagement/ECS/PhysicsComponents.h"

#include <box2d/box2d.h>

namespace RUM {
    class PhysicsSystem : public System{
    public:
        PhysicsSystem();
        ~PhysicsSystem();

        void FixedUpdate(Registry& registry, float fixedDt) override;
        bool HasFixedUpdate() const override { return true; }
    private:

        void CreateBody(entt::entity entity, const TransformComponent& transform, const RigidbodyComponent& rigidbody, const ColliderComponent& collider);
        void CreateColliderShape(b2BodyId body, const ColliderComponent& collider);

        inline float ToMeters(float pixels);

        inline float ToPixels(float meters);

        inline float ToRadians(float degrees);

        inline float ToDegrees(float radians);

        const float mPixelsPerMeter = 100.f;

        b2WorldId mWorld = b2_nullWorldId;
        std::unordered_map<entt::entity, b2BodyId> mBodies;
    };
}