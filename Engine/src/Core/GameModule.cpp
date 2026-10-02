#include "Core/GameModule.h"

#include "Core/Logger.h"

#include <system_error>

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

namespace {

using GetGameModuleApiFn =
    const RUM::Module::GameModuleAPI* (*)();

std::filesystem::path MakeStagedPath(
    const std::filesystem::path& sourcePath) {
    static uint64_t nextId{0};

    for (;;) {
        const auto id = nextId++;
        const auto filename =
            sourcePath.stem().wstring()
            + L"_hot_"
            + std::to_wstring(id)
            + sourcePath.extension().wstring();

        auto candidate = sourcePath.parent_path() / filename;
        std::error_code ec;

        if (!std::filesystem::exists(candidate, ec)) {
            return candidate;
        }
    }
}

} // namespace

namespace RUM {

GameModule::GameModule() {
    mEngineApi.version = 1;
    mEngineApi.structSize = static_cast<std::uint32_t>(sizeof(Module::EngineAPI));
    mEngineApi.context = this;
    mEngineApi.log = &GameModule::Log;
}

GameModule::~GameModule() {
    Unload();
}

bool GameModule::Load(const std::filesystem::path& sourcePath) {
    if (mLibrary || mApi || mInstance) {
        Logger::Log(Logger::ERROR, "A game module is already loaded");
        return false;
    }

    std::error_code ec;
    if (!std::filesystem::is_regular_file(sourcePath, ec)) {
        Logger::Log(Logger::ERROR, "Game module not found: {}", sourcePath.string());
        return false;
    }

    const auto stagedPath = MakeStagedPath(sourcePath);

    std::filesystem::copy_file(sourcePath, stagedPath, std::filesystem::copy_options::none, ec);

    if (ec) {
        Logger::Log(Logger::ERROR, "Could not copy game module: {}", ec.message());
        return false;
    }

    HMODULE library = LoadLibraryW(stagedPath.c_str());
    if (!library) {
        Logger::Log(Logger::ERROR, "LoadLibraryW failed with error {}", GetLastError());
        std::filesystem::remove(stagedPath, ec);
        return false;
    }

    auto getApi = reinterpret_cast<GetGameModuleApiFn>(GetProcAddress(library, "RumGetGameModuleApi"));

    if (!getApi) {
        Logger::Log(Logger::ERROR, "Game module is missing RumGetGameModuleApi");
        FreeLibrary(library);
        std::filesystem::remove(stagedPath, ec);
        return false;
    }

    const Module::GameModuleAPI* api = getApi();

    if (!api ||
        api->version != GAME_MODULE_API_VERSION ||
        api->structSize < sizeof(Module::GameModuleAPI) ||
        !api->create ||
        !api->update ||
        !api->destroy) {
        Logger::Log(Logger::ERROR, "Game module API is invalid or incompatible");
        FreeLibrary(library);
        std::filesystem::remove(stagedPath, ec);
        return false;
    }

    void* instance = api->create(&mEngineApi);
    if (!instance) {
        Logger::Log(Logger::ERROR, "Game module failed to create its instance");
        FreeLibrary(library);
        std::filesystem::remove(stagedPath, ec);
        return false;
    }

    mLibrary = library;
    mApi = api;
    mInstance = instance;
    mLoadedCopy = stagedPath;

    return true;
}

void GameModule::Update(float dt) {
    if (mApi && mInstance) {
        mApi->update(mInstance, dt);
    }
}

void GameModule::Unload() {
    // The instance's destructor code is in the DLL.
    if (mApi && mInstance) {
        mApi->destroy(mInstance);
    }

    mInstance = nullptr;
    mApi = nullptr;

    if (mLibrary) {
        FreeLibrary(static_cast<HMODULE>(mLibrary));
        mLibrary = nullptr;
    }

    if (!mLoadedCopy.empty()) {
        std::error_code ec;
        std::filesystem::remove(mLoadedCopy, ec);
        mLoadedCopy.clear();
    }
}

void GameModule::Log(void* context, const char* message) {
    (void)context;

    if (message) {
        Logger::Log(Logger::LOG, "[GameCode] {}", message);
    }
}

} // namespace RUM