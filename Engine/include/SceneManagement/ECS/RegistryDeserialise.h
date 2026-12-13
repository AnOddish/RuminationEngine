#pragma once

#include <nlohmann/json.hpp>

namespace RUM{
    class RegistryDeSerialise{
    public:
        RegistryDeSerialise(const std::string& json_string){
            mRoot = nlohmann::json::parse(json_string);
        };   
        
        void next_root(){
            mRootIDX++;
            if (mRootIDX >= mRoot.size()){
                // ERROR
                return;
            }
            mCurrent = mRoot[mRootIDX];
            mCurrentIDX = 0;
        }

        void operator()(std::underlying_type_t<entt::entity> &s){
            next_root();
            int size = mCurrent[0].get<int>();
            mCurrentIDX++;
            s = (std::underlying_type_t<entt::entity>)size; // pass amount to entt
        }

        void operator()(entt::entity &entity){
            uint32_t ent = mCurrent[mCurrentIDX].get<uint32_t>();
            entity = entt::entity(ent);
            mCurrentIDX++;
        }

        template<typename T>
        void operator()(entt::entity &ent, T &t){
            nlohmann::json component_data = mCurrentIDX[mCurrentIDX*2];

            auto comp = component_data.get<T>();
            t = comp;

            uint32_t _ent = mCurrentIDX[mCurrentIDX*2-1];
            ent = entt::entity(_ent); // last element is the entity-id
            mCurrentIDX++;
        }
    private:
        nlohmann::json mRoot;
        nlohmann::json mCurrent;

        int mRootIDX = -1;
        int mCurrentIDX = 0;
    };
}