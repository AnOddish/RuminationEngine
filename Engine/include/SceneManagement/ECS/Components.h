#pragma once

#include "Core/AssetManager.h"

#include "nlohmann/json.hpp"

namespace RUM{
    struct TagComponent {
        std::string tag;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(TagComponent, tag)
    };

    struct TransformComponent{
        glm::vec2 position;
        glm::vec2 scale{1.f, 1.f};
        float rotation;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(TransformComponent, position, scale, rotation)
    };

    struct CameraComponent {
        float zoom;
        bool mainCamera;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(CameraComponent, zoom, mainCamera)
    };

    struct TextureComponent {
        AssetID texture;
        int layer;

        NLOHMANN_DEFINE_TYPE_INTRUSIVE(TextureComponent, texture, layer)
    };
}