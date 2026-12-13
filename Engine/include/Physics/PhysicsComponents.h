#pragma once

#include <nlohmann/json.hpp>

namespace RUM{
    enum class BodyType{
        Static,
        Kinematic,
        Dynamic
    };

    NLOHMANN_JSON_SERIALIZE_ENUM(BodyType, {
        {BodyType::Static,    "static"},
        {BodyType::Kinematic, "kinematic"},
        {BodyType::Dynamic,   "dynamic"},
    })

    struct RigidbodyComponent {
        BodyType type = BodyType::Static;
        bool fixedRotation = false;
        float gravityScale = 1.0f;
        float linearDamping = 0.0f;
        float angularDamping = 0.0f;
        bool bullet = false;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(RigidbodyComponent, type, fixedRotation, gravityScale, linearDamping, angularDamping, bullet)
    };

    struct BoxCollider{
        glm::vec2 size{1.f, 1.f};

        bool operator==(const BoxCollider&) const = default;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(BoxCollider, size)
    };

    struct CircleCollider {
        float radius = 0.5f;
        
        bool operator==(const CircleCollider&) const = default;
        NLOHMANN_DEFINE_TYPE_INTRUSIVE(CircleCollider, radius)
    };

    struct ColliderComponent {
        std::variant<BoxCollider, CircleCollider> shape{BoxCollider{}};

        float density = 1.f;
        float friction = 0.3f;
        float restitution = 0.0f;
        bool isSensor = false;
    };

    struct VelocityComponent {
        glm::vec2 linearVelocity = { 0.f, 0.f };
        float angularVelocity = 0;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(VelocityComponent, linearVelocity, angularVelocity)
    };

    // these are intentionally empty because its a dirty flag for either physics components
    struct PhysicsBodyDirty{

    };

    struct PhysicsTransformDirty{

    };

    struct PhysicsVelocityDirty {

    };
}