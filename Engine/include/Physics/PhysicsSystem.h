#pragma once

#include "SceneManagement/ECS/System.h"
#include "SceneManagement/ECS/Entity.h"
#include "Physics/PhysicsComponents.h"

#include <box2d/box2d.h>

namespace RUM {
    class PhysicsSystem : public System{
    public:
        PhysicsSystem();

        void FixedUpdate(Registry& registry, float fixedDt) override;
        bool HasFixedUpdate() const override { return true; }
    };
}