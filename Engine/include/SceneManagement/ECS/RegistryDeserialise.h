#pragma once

#include <nlohmann/json.hpp>

namespace RUM{
    using entity_int = std::underlying_type_t<entt::entity>;

    class RegistryDeSerialise{
    public:
        RegistryDeSerialise(const nlohmann::json& object){
            mRoot = object;
        };   
        
        void beginStorage(const std::string& name) {
            mCountIdx = 0;
            mEntryIdx = 0;
            mEntry = nullptr;
            auto it = mRoot.find(name);
            mCurrent = (it != mRoot.end()) ? &*it : nullptr;
        }

        void operator()(entity_int& size) {
            if (!mCurrent) { size = 0; return; }   // storage missing from file
            size = mCurrent->at("counts").at(mCountIdx++).get<entity_int>();
        }

        void operator()(entt::entity& entity) {
            mEntry = &mCurrent->at("entries").at(mEntryIdx++);
            entity = static_cast<entt::entity>(mEntry->at("entity").get<entity_int>());
        }

        template<typename Component>
        void operator()(Component& component) {
            mEntry->at("data").get_to(component);
        }

    private:
        nlohmann::json mRoot;

        const nlohmann::json* mCurrent = nullptr;
        const nlohmann::json* mEntry = nullptr;
        
        size_t mCountIdx = 0;
        size_t mEntryIdx = 0;
    };
}