#pragma once

#include <entt/entt.hpp>
#include "SceneManagement/Registry.h"

namespace RUM{
    class Scene {
    public:
        Scene();
        Registry mRegistry;

    private:
        friend class Widget;
    };
}