#pragma once

#include "Core/Renderer.h"

#include <random>

// uhh this is dumb because i have to define the map exists so uhh here it is i guess
namespace RUM{
    // uhh this struct exists to make reflection easier :3
    struct AssetID {
        std::uint64_t id = 0;
        std::string fileName;

        bool operator==(const AssetID&) const = default;
    };

    class AssetIDGenerator{
    public:
        static AssetID Generate() {
            static std::mt19937_64 generator{std::random_device{}()};
            static std::uniform_int_distribution<std::uint64_t> distribution;

            return AssetID(distribution(generator));
        }
    };
}

template<>
struct std::hash<RUM::AssetID>{
    std::size_t operator()(const RUM::AssetID& id) const noexcept{
        return std::hash<std::uint64_t>{}(id.id);
    }
};

namespace RUM
{
    // this is a singleton because it permeates throught the code alot further
    class AssetManager{
    public:
        AssetManager(Renderer& renderer) : renderer(renderer) {}
        void RegisterInstance(AssetManager* instance);

        static AssetID ImportTexture(std::filesystem::path path); 
        static SDL_Texture* GetTexture(const AssetID& id);
        static std::vector<AssetID> GetAssetIDs();
    private:
        std::unordered_map<std::filesystem::path, AssetID> mTexturePaths;
        std::unordered_map<AssetID, SDL_Texture*> mTextures;

        static AssetManager* sInstance;
        Renderer& renderer;
    };
} 
