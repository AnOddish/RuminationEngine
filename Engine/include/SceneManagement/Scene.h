#pragma once

#include <entt/entt.hpp>

namespace RUM{
    class Scene {
    public:
        entt::registry mRegistry;

    private:
        friend class Widget;
    };
}