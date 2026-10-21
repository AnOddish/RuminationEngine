#pragma once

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
        AssetID ImportTexture(std::filesystem::path path); 
        AssetID ImportEditorTexture(std::filesystem::path path);
        SDL_Texture* GetTexture(const AssetID& id);
        std::vector<AssetID> GetAssetIDs();

        void SaveManifest();
        void LoadManifest();
    private:
        SDL_Texture* LoadTextureFromFile(const std::filesystem::path& absolutePath);

        std::unordered_map<std::filesystem::path, AssetID> mTexturePaths;
        std::unordered_map<AssetID, SDL_Texture*> mTextures;
    
        std::unordered_map<std::filesystem::path, AssetID> mEditorTexturePaths;
        std::unordered_map<AssetID, SDL_Texture*> mEditorTextures;
    };
} 
