#include "SceneManagement/Scene.h"  

#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/ECS/Entity.h"
#include "Core/ServiceLocator.h"

#include <entt/entt.hpp>

using namespace RUM;

using namespace entt::literals;

Scene::Scene(){
    entt::meta_factory<TransformComponent>()
        .type("Transform Component"_hs)
        .data<&TransformComponent::position, entt::as_ref_t>("position"_hs, "Position")
        .data<&TransformComponent::scale, entt::as_ref_t>("scale"_hs, "Scale")
        .data<&TransformComponent::rotation, entt::as_ref_t>("rotation"_hs, "Rotation");

    mRegistry.RegisterComponent<TransformComponent>("Transform Component");

    entt::meta_factory<CameraComponent>()
        .type("Camera Component")
        .data<&CameraComponent::zoom, entt::as_ref_t>("zoom"_hs, "Zoom")
        .data<&CameraComponent::mainCamera, entt::as_ref_t>("main"_hs, "Main camera?");
    
    mRegistry.RegisterComponent<CameraComponent>("Camera Component");

    entt::meta_factory<TextureComponent>() 
        .type("Texture Component")
        .data<&TextureComponent::texture, entt::as_ref_t>("texture"_hs, "Texture")
        .data<&TextureComponent::layer, entt::as_ref_t>("layer"_hs, "Render Layer");

    mRegistry.RegisterComponent<TextureComponent>("Texture Component");
}

void Scene::Update(float dt) {
    for (auto& system : mSystems) {
        system->Update(mRegistry, dt);
    }
}

void Scene::Render(){
    auto& renderer = ServiceLocator::Get<Renderer>();
    auto view = mRegistry.GetView<TransformComponent, TextureComponent>();
    for (auto& entity : view) {
        auto* sdlRenderer = renderer.GetRenderer();
        auto& transform = view.get<TransformComponent>(entity);
        auto& texture = view.get<TextureComponent>(entity);

        SDL_Texture* texturePtr = ServiceLocator::Get<AssetManager>().GetTexture(texture.texture);
        float width, height; 
        SDL_GetTextureSize(texturePtr, &width, &height);
        SDL_FRect dst {
            transform.position.x, transform.position.y,
            width * transform.scale.x, height * transform.scale.y
        };
        SDL_RenderTextureRotated(sdlRenderer, texturePtr, nullptr, &dst, transform.rotation, nullptr, SDL_FLIP_NONE);
    }
}

std::vector<std::string> Scene::GetSystemNames() {
    std::vector<std::string> names;
    for (auto& system : mSystems) {
        names.push_back(system->mName);
    }
    return std::move(names);
}

std::vector<SystemInfo> Scene::GetSystemInfo() const {
    std::vector<SystemInfo> systems;
    systems.reserve(mSystems.size());

    for (const auto& system : mSystems) {
        systems.push_back({
            system->mName,
            system->GetRequiredComponents()
        });
    }

    return systems;
}
