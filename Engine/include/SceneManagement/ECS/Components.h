#pragma once

#include "Core/AssetManager.h"

namespace RUM{
    struct TagComponent {
        std::string tag;
    };

    struct TransformComponent{
        glm::vec2 position;
        glm::vec2 scale{1.f, 1.f};
        float rotation;
    };

    struct CameraComponent {
        float zoom;
        bool mainCamera;
    };

    struct TextureComponent {
        AssetID texture;
        int layer;
    };
}