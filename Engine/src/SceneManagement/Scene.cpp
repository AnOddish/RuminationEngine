#include <entt/entt.hpp>
#include <nlohmann/json.hpp>
#include <fstream>

#include "Core/ProjectManager.h"
#include "Core/ServiceLocator.h"

#include "SceneManagement/ECS/Components.h"
#include "SceneManagement/Scene.h"  
#include "SceneManagement/ECS/Entity.h"
#include "SceneManagement/ECS/RegistrySerialise.h"
#include "SceneManagement/ECS/RegistryDeserialise.h"

#include "Physics/PhysicsComponents.h"
#include "Physics/PhysicsSystem.h"

#include "Lua/LuaContext.h"

using namespace RUM;

using namespace entt::literals;

Scene::Scene(const std::string& name) : mName(name){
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

    entt::meta_factory<VelocityComponent>()
        .type("Velocity Component")
        .data<&VelocityComponent::linearVelocity, entt::as_ref_t>("linearVelocity"_hs, "Linear Velocity")
        .data<&VelocityComponent::angularVelocity, entt::as_ref_t>("angularVelocity"_hs, "Angular Velocity");

    mRegistry.RegisterComponent<VelocityComponent>("Velocity Component");
    mRegistry.mRegistry.on_update<VelocityComponent>().connect<&Registry::MarkPhysicsVelocityDirty>(mRegistry);

    mSystems.push_back(std::make_unique<PhysicsSystem>());
}

void Scene::Load(const std::filesystem::path& path) {
    using json = nlohmann::json;

    std::fstream fileIn = std::fstream{path};
    json jsonFile = json::parse(fileIn);
    fileIn.close();

    mName = jsonFile["name"];

    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    auto& luaContext = ServiceLocator::Get<LuaContext>();
    for (const auto& componentPath : jsonFile["components"]){
        auto path = projectManager.GetProjectPath() / "components" / componentPath;
        auto result = luaContext.LoadLuaComponent(path);
        std::string error = "";
        if (result.schema != std::nullopt){
            mRegistry.RegisterLuaComponent(result.schema.value(), error);
        }
    }

    for (const auto& system : jsonFile["systems"]) {
        if (system.get<std::string>().ends_with(".lua")){
            std::filesystem::path path = projectManager.GetProjectPath() / "systems" / system.get<std::string>();
            std::cout << path << std::endl;
            auto result = luaContext.LoadLuaSystem(path);
            mSystems.push_back(std::move(result.system));
        }
    }

    // load the entities
    RegistryDeSerialise deserialiser(jsonFile["entities"]);
    entt::snapshot_loader loader{mRegistry.mRegistry};

    deserialiser.beginStorage("entities");
    loader.get<entt::entity>(deserialiser);
            
    deserialiser.beginStorage("TagComponent");
    loader.get<TagComponent>(deserialiser);

    deserialiser.beginStorage("TransformComponent");
    loader.get<TransformComponent>(deserialiser);

    deserialiser.beginStorage("CameraComponent");
    loader.get<CameraComponent>(deserialiser);

    deserialiser.beginStorage("TextureComponent");
    loader.get<TextureComponent>(deserialiser);

    deserialiser.beginStorage("RigidbodyComponent");
    loader.get<RigidbodyComponent>(deserialiser);

    deserialiser.beginStorage("ColliderComponent");
    loader.get<ColliderComponent>(deserialiser);

    deserialiser.beginStorage("VelocityComponent");
    loader.get<VelocityComponent>(deserialiser);

    for (const auto& [name, schema] : mRegistry.mLuaComponents){
        deserialiser.beginStorage(name);
        loader.get<LuaComponentData>(deserialiser, schema.storageID);
    }

    auto& reg = mRegistry.mRegistry;
}

void Scene::Save() {
    using json = nlohmann::json;
    auto& projectManager = ServiceLocator::Get<ProjectManager>();

    json jsonFile = json::object();
    jsonFile["name"] = mName;

    json systemArray = json::array();
    for (const auto& system : GetSystemNames()) {
        systemArray.push_back(system);
    }

    jsonFile["systems"] = systemArray;
    for (const auto& component : mRegistry.GetLuaPaths()){
        jsonFile["components"].push_back(component);
    }

    RegistrySerialiser serialiser{};

    entt::basic_snapshot snapshot(mRegistry.mRegistry);
    serialiser.beginStorage("entities");
    snapshot.get<entt::entity>(serialiser);
            
    serialiser.beginStorage("TagComponent");
    snapshot.get<TagComponent>(serialiser);

    serialiser.beginStorage("TransformComponent");
    snapshot.get<TransformComponent>(serialiser);

    serialiser.beginStorage("CameraComponent");
    snapshot.get<CameraComponent>(serialiser);

    serialiser.beginStorage("TextureComponent");
    snapshot.get<TextureComponent>(serialiser);

    serialiser.beginStorage("RigidbodyComponent");
    snapshot.get<RigidbodyComponent>(serialiser);

    serialiser.beginStorage("ColliderComponent");
    snapshot.get<ColliderComponent>(serialiser);

    serialiser.beginStorage("VelocityComponent");
    snapshot.get<VelocityComponent>(serialiser);

    for (const auto& [name, schema] : mRegistry.mLuaComponents){
        serialiser.beginStorage(name);
        snapshot.get<LuaComponentData>(serialiser, schema.storageID);
    }

    jsonFile["entities"] = serialiser.GetRoot();

    std::string fileName = mName + ".json";
    std::ofstream fileOut = std::ofstream(projectManager.GetProjectPath() / "scenes" / fileName);
    fileOut << jsonFile.dump(4);
    fileOut.close();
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
