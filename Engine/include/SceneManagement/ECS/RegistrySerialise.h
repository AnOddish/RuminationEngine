#pragma once

#include <nlohmann/json.hpp>
#include "Core/AssetManager.h"

#include "Physics/PhysicsComponents.h"

namespace nlohmann {
    template<>
    struct adl_serializer<glm::vec2> {
        static void to_json(json& j, const glm::vec2& v) {
            j = json::array({ v.x, v.y });
        }
        static void from_json(const json& j, glm::vec2& v) {
            v.x = j.at(0).get<float>();
            v.y = j.at(1).get<float>();
        }
    };

    template<>
    struct adl_serializer<RUM::AssetID> {
        static void to_json(json& j, const RUM::AssetID& handle) {
            j = json{ {"id", handle.id}, {"file", handle.fileName} };
        }
        static void from_json(const json& j, RUM::AssetID& handle) {
            handle.id = j.at("id").get<std::uint64_t>();
            handle.fileName = j.value("file", "");
        }
    };
}

namespace RUM{
    class RegistrySerialiser{
    public:
        RegistrySerialiser() {
            mRoot = nlohmann::json::array();
        }

    void operator()(std::underlying_type_t<entt::entity> size) {
        int a = 0;
        if (!mCurrent.empty()){
            mRoot.push_back(mCurrent);
        }
        mCurrent = nlohmann::json::array();
        mCurrent.push_back(size);
    } 

    void operator()(entt::entity entity) {
        mCurrent.push_back(static_cast<uint32_t>(entity));
    }

    template<typename Component>
    void operator()(const Component& component){
        nlohmann::json json = component;
        mCurrent.push_back(json);
    }
    
    void Close(){
        if (!mCurrent.empty()) {
            mRoot.push_back(mCurrent);
        }
    }

    nlohmann::json GetRoot() const {
        return mRoot;
    }

    private:
        nlohmann::json mRoot;
        nlohmann::json mCurrent;
    };

    inline void to_json(nlohmann::json& j, const ColliderComponent& c) {
        j = nlohmann::json{
            {"density", c.density},
            {"friction", c.friction},
            {"restitution", c.restitution},
            {"isSensor", c.isSensor}
        };

        if (const auto* box = std::get_if<BoxCollider>(&c.shape)) {
            j["shape"] = { {"type", "box"}, {"size", box->size} };
        } else if (const auto* circle = std::get_if<CircleCollider>(&c.shape)) {
            j["shape"] = { {"type", "circle"}, {"radius", circle->radius} };
        }
    }

    inline void from_json(const nlohmann::json& j, ColliderComponent& c) {
        c.density     = j.value("density", 1.f);
        c.friction    = j.value("friction", 0.3f);
        c.restitution = j.value("restitution", 0.f);
        c.isSensor    = j.value("isSensor", false);

        if (!j.contains("shape")) { c.shape = BoxCollider{}; return; }

        const auto& s = j.at("shape");
        const std::string type = s.value("type", "box");

        if (type == "circle") {
            c.shape = CircleCollider{ s.value("radius", 0.5f) };
        } else {
            c.shape = BoxCollider{ s.value("size", glm::vec2{1.f, 1.f}) };
        }
    }
}