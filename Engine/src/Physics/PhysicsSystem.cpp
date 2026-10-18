#include "Physics/PhysicsSystem.h"

#include <numbers>

#include <unordered_set>
#include <algorithm>

#include "Physics/PhysicsService.h"
#include "Physics/PhysicsHelper.h"
#include "Core/ServiceLocator.h"

using namespace RUM;

PhysicsSystem::PhysicsSystem() {
    mName = "Physics System";
    mRequiredComponents = {
        "Transform Component", "Rigidbody Component", "Collider Component"
    };
}

void PhysicsSystem::FixedUpdate(Registry& registry, float fixedDt){
    auto& physicsService = ServiceLocator::Get<PhysicsService>();
    auto view = registry.GetView<TransformComponent, RigidbodyComponent, ColliderComponent>();


    physicsService.UpdateBodies(registry);

    b2World_Step(physicsService.GetWorld(), fixedDt, 4);

    for (entt::entity entity : view) {
        const auto& rigidbody = view.get<RigidbodyComponent>(entity);

        // Static and kinematic transforms are not driven by this first version.
        if (rigidbody.type != BodyType::Dynamic) {
            continue;
        }

        const b2BodyId body = physicsService.GetBody(entity);
        const b2Vec2 position = b2Body_GetPosition(body);
        const b2Rot rotation = b2Body_GetRotation(body);

        auto& transform = view.get<TransformComponent>(entity);

        transform.position = PhysicsHelper::ToPixelsVector(position);
        transform.rotation = PhysicsHelper::ToDegrees(b2Rot_GetAngle(rotation));

        // sync the velocity data.
        if (registry.Has<VelocityComponent>(entity)) {
            auto& velocity = registry.Get<VelocityComponent>(entity);
            const b2Vec2 linearVel = b2Body_GetLinearVelocity(body);
            velocity.linearVelocity = PhysicsHelper::ToPixelsVector(linearVel);
            velocity.angularVelocity = PhysicsHelper::ToDegrees(b2Body_GetAngularVelocity(body));
        }
    }
}