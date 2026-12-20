#include "Core/AssetManager.h"

#include "Core/Logger.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <nlohmann/json.hpp>

#include "Core/ServiceLocator.h"
#include "Core/Renderer.h"
#include "Core/ProjectManager.h"

using namespace RUM;

AssetID AssetManager::ImportTexture(std::filesystem::path path) {
    if (!std::filesystem::exists(path)) {
        Logger::Log(Logger::ERROR, "Asset Not found at {}", path.string());
        return {};
    }

    std::filesystem::path absolutePath = std::filesystem::weakly_canonical(path);

    // the key is what identifies the asset; the absolute path is what we load from
    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::filesystem::path key = absolutePath;
    if (projectManager.GetProjectPath() != std::filesystem::path{}) {
        auto assetsRoot = std::filesystem::weakly_canonical(projectManager.GetProjectPath() / "assets");
        key = absolutePath.lexically_relative(assetsRoot);
    }

    if (auto it = mTexturePaths.find(key); it != mTexturePaths.end()) {
        return it->second;
    }

    SDL_Texture* texture = LoadTextureFromFile(absolutePath);
    if (!texture) return {};

    AssetID id = AssetIDGenerator::Generate();
    id.fileName = key.filename().string();
    mTexturePaths[key] = id;
    mTextures[id] = texture;
    return id;
}

AssetID AssetManager::ImportEditorTexture(std::filesystem::path path){
    if (path.is_relative()) {
        path = "./" / path;
    }

    if (!std::filesystem::exists(path)) {
        Logger::Log(Logger::ERROR, "Editor asset not found at {}", path.string());
        return {};
    }

    std::filesystem::path absolutePath = std::filesystem::weakly_canonical(path);
    std::filesystem::path key = absolutePath.lexically_relative(
    std::filesystem::weakly_canonical("./"));

    if (auto it = mEditorTexturePaths.find(key); it != mEditorTexturePaths.end()) {
        return it->second;
    }

    SDL_Texture* texture = LoadTextureFromFile(absolutePath);
    if (!texture) return {};

    AssetID id = AssetIDGenerator::Generate();
    id.fileName = key.filename().string();
    mEditorTexturePaths[key] = id;
    mEditorTextures[id] = texture;
    return id;
}


SDL_Texture* AssetManager::GetTexture(const AssetID& id){
    if (auto it = mTextures.find(id); it != mTextures.end()) return it->second;
    if (auto it = mEditorTextures.find(id); it != mEditorTextures.end()) return it->second;

    Logger::Log(Logger::ERROR, "No texture for asset {}", id.fileName);
    return nullptr;
}

std::vector<AssetID> AssetManager::GetAssetIDs() {
    std::vector<AssetID> assetIDs;
    assetIDs.reserve(mTextures.size());

    for (const auto& entry : mTextures) {
        assetIDs.push_back(entry.first);
    }
    return assetIDs;
}

void AssetManager::SaveManifest() {
    using json = nlohmann::json;

    json manifest = json::object();
    for (const auto& [path, id] : mTexturePaths) {
        manifest[path.generic_string()] = id.id;
    }

    auto& projectManager = ServiceLocator::Get<ProjectManager>();

    std::ofstream file(projectManager.GetProjectPath() / "assets/manifest.json");
    file << manifest.dump(4);
    file.close();
}

void AssetManager::LoadManifest() {
    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::ifstream file(projectManager.GetProjectPath() / "assets/manifest.json");
    if (!file){
        Logger::Log(Logger::ERROR, "No project asset manifest found!");
        return;
    }

    using json = nlohmann::json;
    json manifest = json::parse(file);
    for (auto& [file, id] : manifest.items()){
        std::filesystem::path path = {file};
        AssetID assetID;
        assetID.fileName = path.filename().string();
        assetID.id = id;
        
        std::filesystem::path absolutePath = projectManager.GetProjectPath() / "assets" / path;
        SDL_Texture* texture = LoadTextureFromFile(absolutePath);
        mTexturePaths[file] = assetID;
        mTextures[assetID] = texture;
    }

    file.close();
}

SDL_Texture* AssetManager::LoadTextureFromFile(const std::filesystem::path& absolutePath) {
    int width, height, channels;
    unsigned char* data = stbi_load(absolutePath.string().c_str(), &width, &height, &channels, 4);
    if (!data) {
        Logger::Log(Logger::ERROR, "Failed to load {}: {}", absolutePath.string(), stbi_failure_reason());
        return nullptr;
    }

    SDL_Surface* surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_RGBA32, data, width * 4);
    if (!surface) {
        Logger::Log(Logger::ERROR, "Failed to create surface for {}", absolutePath.string());
        stbi_image_free(data);
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(ServiceLocator::Get<Renderer>().GetRenderer(), surface);

    // the texture holds its own copy, so both are safe to free now
    SDL_DestroySurface(surface);
    stbi_image_free(data);

    if (!texture) {
        Logger::Log(Logger::ERROR, "Failed to create texture for {}", absolutePath.string());
    }
    return texture;
}