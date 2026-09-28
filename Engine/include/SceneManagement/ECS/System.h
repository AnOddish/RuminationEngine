#pragma once

namespace RUM {
    class System {
    public:
        virtual ~System() = default;

        virtual void Update(float dt) = 0;
    };
}