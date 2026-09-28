#include "Core/AssetManager.h"

#include "Core/Logger.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using namespace RUM;

void AssetManager::RegisterInstance(AssetManager* instance) {
    sInstance = instance;
    Logger::LogTrace(Logger::LOG, "Registered");
}

AssetID AssetManager::ImportTexture(std::filesystem::path path) {
    if (!sInstance) {
        Logger::LogTrace(Logger::ERROR, "Asset Manager not registed!");
        return {};
    }

    if (sInstance->mTexturePaths.contains(path)) {
        return sInstance->mTexturePaths[path];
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
    sInstance->mTexturePaths[path] = id;
    sInstance->mTextures[id] = SDL_CreateTextureFromSurface(sInstance->renderer.GetRenderer(), surface);
    SDL_DestroySurface(surface);
    stbi_image_free(data);
    return id;
}

SDL_Texture* AssetManager::GetTexture(const AssetID& id){
    if (!sInstance) {
        Logger::LogTrace(Logger::ERROR, "Asset Manager not registed!");
        return nullptr;
    }

    /// 0 is used for no texture
    if (id.id == 0) {
        return nullptr;
    }

    auto it = sInstance->mTextures.find(id);
    if (it == sInstance->mTextures.end()) {
        Logger::Log(Logger::WARNING, "Texture not found");
        return nullptr;
    }

    return it->second;
}

std::vector<AssetID> AssetManager::GetAssetIDs() {
    if (!sInstance) {
        Logger::LogTrace(Logger::ERROR, "Asset Manager not registed!");
        return {};
    }

    std::vector<AssetID> assetIDs;
    assetIDs.reserve(sInstance->mTextures.size());

    for (const auto& entry : sInstance->mTextures) {
        assetIDs.push_back(entry.first);
    }
    return assetIDs;
}

AssetManager* AssetManager::sInstance = nullptr;