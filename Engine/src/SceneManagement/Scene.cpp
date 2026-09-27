#include "SceneManagement/Scene.h"  

#include "SceneManagement/Components.h"

#include <entt/entt.hpp>

using namespace RUM;

using namespace entt::literals;

Scene::Scene() {
    entt::meta_factory<TransformComponent>()
        .type("Transform Component"_hs)
        .data<&TransformComponent::position, entt::as_ref_t>("position"_hs, "Position")
        .data<&TransformComponent::scale, entt::as_ref_t>("scale"_hs, "Scale")
        .data<&TransformComponent::rotation, entt::as_ref_t>("rotation"_hs, "Rotation");

    mRegistry.RegisterComponent<TransformComponent>("Transform Component");

    entt::meta_factory<CameraComponent>()
        .type("Camera Component")
        .data<&CameraComponent::zoom, entt::as_ref_t>("zoom"_hs, "Zoom")
        .data<&CameraComponent::mainCamera, entt::as_ref_t>("main"_hs, "Is main camera");
    
    mRegistry.RegisterComponent<CameraComponent>("Camera Component");

    entt::meta_factory<TextureComponent>() 
        .type("Texture Component")
        .data<&TextureComponent::texture, entt::as_ref_t>("texture"_hs, "Texture")
        .data<&TextureComponent::layer, entt::as_ref_t>("layer"_hs, "Render Layer");

    mRegistry.RegisterComponent<TextureComponent>("Texture Component");
}