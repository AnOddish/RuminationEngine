#pragma once

namespace RUM{
    struct TagComponent {
        std::string tag;
    };

    struct TransformComponent{
        glm::vec2 position;
        glm::vec2 scale;
        float rotation;
    };

    struct CameraComponent {
        float zoom;
        bool mainCamera;
    };
}