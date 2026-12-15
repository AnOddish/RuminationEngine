#pragma once

#include <nlohmann/json.hpp>
#include "Core/AssetManager.h"

#include "Physics/PhysicsComponents.h"
#include "Lua/LuaComponentData.h"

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

    template<>
    struct adl_serializer<RUM::LuaFieldValue> {
        static void to_json(json& j, const RUM::LuaFieldValue& v) {
            std::visit([&j](const auto& value) { j = value; }, v);
        }
        static void from_json(const json& j, RUM::LuaFieldValue& v) {
            if (j.is_boolean())             v = j.get<bool>();
            else if (j.is_number_integer()) v = j.get<int>();
            else if (j.is_number_float())   v = j.get<float>();
            else if (j.is_array())          v = j.get<glm::vec2>();
            else if (j.is_string())         v = j.get<std::string>();
            else throw std::runtime_error("Unsupported Lua field value in JSON");
        }
    };
}

namespace RUM{
    class RegistrySerialiser{
    public:
        RegistrySerialiser() {
            mRoot = nlohmann::json::object();
        }

        void beginStorage(const std::string& name) {
            mCurrent = &mRoot[name];
            *mCurrent = {
                {"counts",  nlohmann::json::array()},
                {"entries", nlohmann::json::array()}
            };
        }

        void operator()(std::underlying_type_t<entt::entity> size) {
            (*mCurrent)["counts"].push_back(size);
        } 

        void operator()(entt::entity entity) {
            (*mCurrent)["entries"].push_back({
                {"entity", static_cast<std::underlying_type_t<entt::entity>>(entity)}
            });
        }

        template<typename Component>
        void operator()(const Component& component){
            (*mCurrent)["entries"].back()["data"] = component;
        }

        template<typename T>
        void SaveStorage(entt::snapshot& s, RegistrySerialiser& ser, const char* name) {
            ser.beginStorage(name);
            s.get<T>(ser);
        }

        const nlohmann::json& GetRoot() const {
            return mRoot;
        }

    private:
        nlohmann::json mRoot;
        nlohmann::json* mCurrent = nullptr;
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

    inline void to_json(nlohmann::json& j, const LuaComponentData& d) {
        j = nlohmann::json::object();
        for (const auto& [name, value] : d.fields) j[name] = value;
    }

    inline void from_json(const nlohmann::json& j, LuaComponentData& d) {
        d.fields.clear();
        for (const auto& [name, value] : j.items())
            d.fields[name] = value.get<LuaFieldValue>();
    }
}