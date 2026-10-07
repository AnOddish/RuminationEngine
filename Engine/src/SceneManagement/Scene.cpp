#include "SceneManagement/Scene.h"  

#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/ECS/Entity.h"
#include "Core/ServiceLocator.h"

#include <entt/entt.hpp>
#include "Physics/PhysicsComponents.h"
#include "Physics/PhysicsSystem.h"

using namespace RUM;

using namespace entt::literals;

Scene::Scene(){
    entt::meta_factory<TransformComponent>()
        .type("Transform Component")
        .data<&TransformComponent::position, entt::as_ref_t>("position"_hs, "Position")
        .data<&TransformComponent::scale, entt::as_ref_t>("scale"_hs, "Scale")
        .data<&TransformComponent::rotation, entt::as_ref_t>("rotation"_hs, "Rotation");

    mRegistry.RegisterComponent<TransformComponent>("Transform Component");
    mRegistry.mRegistry.on_update<TransformComponent>().connect<&Registry::MarkPhysicsTransformDirty>(mRegistry);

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

    entt::meta_factory<BodyType>()
        .type("BodyType"_hs)
        .data<BodyType::Static>("Static"_hs, "Static")
        .data<BodyType::Kinematic>("Kinematic"_hs, "Kinematic")
        .data<BodyType::Dynamic>("Dynamic"_hs, "Dynamic");

    entt::meta_factory<RigidbodyComponent>()
        .type("Rigidbody Component")
        .data<&RigidbodyComponent::type, entt::as_ref_t>("type"_hs, "Body Type")
        .data<&RigidbodyComponent::fixedRotation, entt::as_ref_t>("fixedRotation"_hs, "Fixed Rotation")
        .data<&RigidbodyComponent::gravityScale, entt::as_ref_t>("gravityScale"_hs, "Gravity Scale")
        .data<&RigidbodyComponent::linearDamping, entt::as_ref_t>("linearDamping"_hs, "Linear Damping")
        .data<&RigidbodyComponent::angularDamping, entt::as_ref_t>("angularDamping"_hs, "Angular Damping")
        .data<&RigidbodyComponent::bullet, entt::as_ref_t>("bullet"_hs, "Is Bullet");

    mRegistry.RegisterComponent<RigidbodyComponent>("Rigidbody Component");
    mRegistry.mRegistry.on_update<RigidbodyComponent>().connect<&Registry::MarkPhysicsBodyDirty>(mRegistry);

    entt::meta_factory<ColliderComponent>()
        .type("Collider Component")
        .data<&ColliderComponent::shape, entt::as_ref_t>("shape"_hs, "Shape")
        .data<&ColliderComponent::density, entt::as_ref_t>("density"_hs, "Density")
        .data<&ColliderComponent::friction, entt::as_ref_t>("friction"_hs, "Friction")
        .data<&ColliderComponent::restitution, entt::as_ref_t>("resititution"_hs, "Restitution")
        .data<&ColliderComponent::isSensor, entt::as_ref_t>("isSensor"_hs, "Is Sensor");
    
    mRegistry.RegisterComponent<ColliderComponent>("Collider Component");
    mRegistry.mRegistry.on_update<ColliderComponent>().connect<&Registry::MarkPhysicsBodyDirty>(mRegistry);

    mSystems.push_back(std::make_unique<PhysicsSystem>());
}

void Scene::Update(float dt) {
    mFixedAccumulator += dt;
    for (auto& system : mSystems) {
        system->Update(mRegistry, dt);
    }

    while (mFixedAccumulator >= FixedDt) {
        for (auto& system : mSystems) {
            system->FixedUpdate(mRegistry, FixedDt);
        }
        mFixedAccumulator -= FixedDt;
    }
}

void Scene::Render(){
    //auto& renderer = ServiceLocator::Get<Renderer>();
    //auto view = mRegistry.GetView<TransformComponent, TextureComponent>();
    //for (auto& entity : view) {
    //    auto* sdlRenderer = renderer.GetRenderer();
    //    auto& transform = view.get<TransformComponent>(entity);
    //    auto& texture = view.get<TextureComponent>(entity);

    //    SDL_Texture* texturePtr = ServiceLocator::Get<AssetManager>().GetTexture(texture.texture);
    //    float width, height; 
    //    SDL_GetTextureSize(texturePtr, &width, &height);
    //    SDL_FRect dst {
    //        transform.position.x, transform.position.y,
    //        width * transform.scale.x, height * transform.scale.y
    //    };
    //    SDL_RenderTextureRotated(sdlRenderer, texturePtr, nullptr, &dst, transform.rotation, nullptr, SDL_FLIP_NONE);
    //}

    renderer.Render(mRegistry);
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
            system->GetRequiredComponents(),
            system->HasUpdate(),
            system->HasFixedUpdate()
        });
    }

    return systems;
}
