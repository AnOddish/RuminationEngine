#include "SceneManagement/ECS/Systems/PhysicsSystem.h"

#include <numbers>

#include <unordered_set>
#include <algorithm>

using namespace RUM;

PhysicsSystem::PhysicsSystem() {
    b2WorldDef worldDef = b2DefaultWorldDef();

    worldDef.gravity = {0.0f, 9.8f};

    mWorld = b2CreateWorld(&worldDef);
    mName = "Physics System";
    mRequiredComponents = {
        "Transform Component", "Rigidbody Component", "Collider Component"
    };
}

PhysicsSystem::~PhysicsSystem() {
    if (b2World_IsValid(mWorld)){
        b2DestroyWorld(mWorld);
    }
}

void PhysicsSystem::FixedUpdate(Registry& registry, float fixedDt){
    if (!b2World_IsValid(mWorld)){
        return;
    }

    auto view = registry.GetView<TransformComponent, RigidbodyComponent, ColliderComponent>();

    std::unordered_set<entt::entity> activeEntities;

    // add new entities or recreate dirty ones
    for (auto entity : view) {
        activeEntities.emplace(entity);
        auto bodyIt = mBodies.find(entity);
        
        auto& transform = registry.Get<TransformComponent>(entity);
        auto& rigidbody = registry.Get<RigidbodyComponent>(entity);
        auto& collider = registry.Get<ColliderComponent>(entity);

        bool dirty = registry.Has<PhysicsBodyDirty>(entity);

        if (bodyIt == mBodies.end()) {
            CreateBody(entity, transform, rigidbody, collider);
        } else if (dirty) {
            /// recreate dirty bodies that got changed
            b2BodyId oldBody = bodyIt->second;

            b2Vec2 position = b2Body_GetPosition(oldBody);
            b2Rot rotation = b2Body_GetRotation(oldBody);
            b2Vec2 linearVelocity = b2Body_GetLinearVelocity(oldBody);
            float angularVelocity = b2Body_GetAngularVelocity(oldBody);

            b2DestroyBody(oldBody);
            mBodies.erase(bodyIt);

            CreateBody(entity, transform, rigidbody, collider);

            const b2BodyId newBody = mBodies.at(entity);
            b2Body_SetTransform(newBody, position, rotation);

            if (rigidbody.type != BodyType::Static) {
                b2Body_SetLinearVelocity(newBody, linearVelocity);
                b2Body_SetAngularVelocity(newBody, angularVelocity);
            }
        }

        if (dirty) {
            registry.Remove<PhysicsBodyDirty>(entity);
        }

        if (registry.Has<PhysicsTransformDirty>(entity)) {
            const b2Vec2 position{ToMeters(transform.position.x), ToMeters(transform.position.y)};
            const b2Rot rotation = b2MakeRot(ToRadians(transform.rotation));

            b2Body_SetTransform(mBodies.at(entity), position, rotation);
            registry.Remove<PhysicsTransformDirty>(entity);
        }
    }

    // remove entities that no longer exist 
    std::erase_if(mBodies, [&](const auto& entry){
        const auto& [entity, body] = entry;
        
        if (activeEntities.contains(entity)){
            return false;
        }

        b2DestroyBody(body);
        return true;
    });


    b2World_Step(mWorld, fixedDt, 4);

    for (entt::entity entity : view) {
        const auto& rigidbody = view.get<RigidbodyComponent>(entity);

        // Static and kinematic transforms are not driven by this first version.
        if (rigidbody.type != BodyType::Dynamic) {
            continue;
        }

        const b2BodyId body = mBodies.at(entity);
        const b2Vec2 position = b2Body_GetPosition(body);
        const b2Rot rotation = b2Body_GetRotation(body);

        auto& transform = view.get<TransformComponent>(entity);

        transform.position = {ToPixels(position.x), ToPixels(position.y)};
        transform.rotation = ToDegrees(b2Rot_GetAngle(rotation));
    }
}

void PhysicsSystem::CreateBody(entt::entity entity, const TransformComponent& transform, const RigidbodyComponent& rigidbody, const ColliderComponent& collider){
    b2BodyDef bodyDef = b2DefaultBodyDef();
    
    // position
    bodyDef.position = {ToMeters(transform.position.x), ToMeters(transform.position.y)};
    bodyDef.rotation = b2MakeRot(ToRadians(transform.rotation));


    // rigidbody
    switch (rigidbody.type) {
        case BodyType::Static:
            bodyDef.type =  b2BodyType::b2_staticBody;
            break;
        case BodyType::Kinematic:
            bodyDef.type =  b2BodyType::b2_kinematicBody;
            break;        
        case BodyType::Dynamic:
            bodyDef.type =  b2BodyType::b2_dynamicBody;
            break;
    }

    bodyDef.fixedRotation = rigidbody.fixedRotation;
    bodyDef.gravityScale = rigidbody.gravityScale;
    bodyDef.linearDamping = rigidbody.linearDamping;
    bodyDef.angularDamping = rigidbody.angularDamping;
    bodyDef.isBullet = rigidbody.bullet;

    b2BodyId body = b2CreateBody(mWorld, &bodyDef);
    // create the collider
    CreateColliderShape(body, collider);
    mBodies[entity] = body;

}

void PhysicsSystem::CreateColliderShape(b2BodyId body, const ColliderComponent& collider) {
    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = collider.density;
    shapeDef.material.friction = collider.friction;
    shapeDef.material.restitution = collider.restitution;
    shapeDef.isSensor = collider.isSensor;
    std::visit(
        [&](const auto& geometry)
        {
            using Shape = std::decay_t<decltype(geometry)>;

            if constexpr (std::is_same_v<Shape, RUM::BoxCollider>)
            {
                // BoxCollider::size is the full width and height.
                // b2MakeBox expects half-width and half-height.
                const b2Polygon box = b2MakeBox(
                    geometry.size.x * 0.5f,
                    geometry.size.y * 0.5f);

                b2CreatePolygonShape(body, &shapeDef, &box);
            }
            else if constexpr (std::is_same_v<Shape, RUM::CircleCollider>)
            {
                b2Circle circle{};
                circle.center = {0.0f, 0.0f}; // centered on the body
                circle.radius = geometry.radius;

                b2CreateCircleShape(body, &shapeDef, &circle);
            }
        },
        collider.shape);
}

float PhysicsSystem::ToMeters(float pixels) {
    return pixels / mPixelsPerMeter;
}

float PhysicsSystem::ToPixels(float meters) {
    return meters * mPixelsPerMeter;
}

float PhysicsSystem::ToRadians(float degrees) {
    return degrees * (std::numbers::pi_v<float> / 180.f);
}

float PhysicsSystem::ToDegrees(float radians) {
    return radians * (180.f / std::numbers::pi_v<float>);
}

