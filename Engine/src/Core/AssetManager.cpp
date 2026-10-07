#include "Core/AssetManager.h"

#include "Core/Logger.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Core/ServiceLocator.h"
#include "Core/Renderer.h"

using namespace RUM;

AssetID AssetManager::ImportTexture(std::filesystem::path path) {

    if (mTexturePaths.contains(path)) {
        return mTexturePaths[path];
    }

    if (!std::filesystem::exists(path)){
        Logger::Log(Logger::ERROR, "Asset Not found at {}", path.string());
        return {};
    }

    int width, height, channels;
    std::string fileNameString = path.string();
    unsigned char* data = stbi_load(fileNameString.c_str(), &width, &height, &channels, 4);
    
    SDL_Surface* surface = SDL_CreateSurfaceFrom(
        width,
        height,
        SDL_PIXELFORMAT_RGBA32,
        data,
        width * 4
    );

    AssetID id = AssetIDGenerator::Generate();
    id.fileName = path.filename().string();
    // cache the path
    mTexturePaths[path] = id;
    mTextures[id] = SDL_CreateTextureFromSurface(ServiceLocator::Get<Renderer>().GetRenderer(), surface);
    SDL_DestroySurface(surface);
    stbi_image_free(data);
    return id;
}

SDL_Texture* AssetManager::GetTexture(const AssetID& id){
    /// 0 is used for no texture
    if (id.id == 0) {
        return nullptr;
    }

    auto it = mTextures.find(id);
    if (it == mTextures.end()) {
        Logger::Log(Logger::WARNING, "Texture not found");
        return nullptr;
    }

    return it->second;
}

std::vector<AssetID> AssetManager::GetAssetIDs() {
    std::vector<AssetID> assetIDs;
    assetIDs.reserve(mTextures.size());

    for (const auto& entry : mTextures) {
        assetIDs.push_back(entry.first);
    }
    return assetIDs;
}