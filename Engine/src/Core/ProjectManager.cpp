#include "Core/ProjectManager.h"
#include "Core/Logger.h"

#include <nlohmann/json.hpp>
#include <fstream>

#include "Core/ServiceLocator.h"
#include "Core/Window.h"
#include "Core/AssetManager.h"
#include "Core/InputManager.h"
#include "SceneManagement/SceneManager.h"

#include "miniz.h"

using namespace RUM;

void ProjectManager::OpenProject(std::filesystem::path projectPath) {
    using json = nlohmann::json;

    json projectFile;

    std::ifstream fileIn{projectPath / "GameProject.json"};
    fileIn >> projectFile;
    fileIn.close();
    
    std::string name = projectFile["name"];
    std::string defaultScene = projectFile["default scene"];
    mCurrentProjectPtr = std::make_unique<Project>(
        name,
        projectPath,
        defaultScene
    );
    name = "Rumination Engine: " + name;
    ServiceLocator::Get<Window>().RenameWindow(name);
    
    ServiceLocator::Get<AssetManager>().LoadManifest();
    ServiceLocator::Get<InputManager>().LoadManifest();
    ServiceLocator::Get<SceneManager>().Clear();
    ServiceLocator::Get<SceneManager>().LoadSceneManifest();
    ServiceLocator::Get<SceneManager>().SetActiveScene(defaultScene);
}

void ProjectManager::NewProject(std::filesystem::path path, std::string name) {
    std::filesystem::create_directory(path / "assets");
    std::filesystem::create_directory(path / "scenes");
    std::filesystem::create_directory(path / "systems");
    std::filesystem::create_directories(path / "components");
    using json = nlohmann::json;

    json projectFile = json::object();
    projectFile["name"] = name;
    projectFile["default scene"] = "Default Scene";

    std::ofstream projectFileOut(path / "GameProject.json");
    projectFileOut << projectFile.dump(4);
    projectFileOut.close();

    std::ofstream keybindsFile(path / "keybinds.json");
    keybindsFile.close();

    ServiceLocator::Get<Window>().RenameWindow("Rumination Editor: " + name);
    mCurrentProjectPtr = std::make_unique<Project>(
        name,
        path,
        "Default Scene"
    );
}

void ProjectManager::Export(std::filesystem::path path) {
    mz_zip_archive runtimeZip{};
    if (!mz_zip_reader_init_file(&runtimeZip, "./Runtime.zip", 0)) {
        throw std::runtime_error("Cannot open runtime zip!");
    }

    auto exePath = (path / "GameRuntime.exe").string();
    mz_zip_reader_extract_file_to_file(&runtimeZip, "GameRuntime.exe", exePath.c_str(), 0);
    auto exeNewName = path / (mCurrentProjectPtr->name + ".exe");
    std::filesystem::rename(exePath, exeNewName);
    auto sdlPath = (path / "SDL3.dll").string();
    mz_zip_reader_extract_file_to_file(&runtimeZip, "SDL3.dll", sdlPath.c_str(), 0);
    
    mz_zip_reader_end(&runtimeZip);

    std::filesystem::copy(mCurrentProjectPtr->projectPath / "assets", path / "assets");
    std::filesystem::copy(mCurrentProjectPtr->projectPath / "scenes", path / "scenes");
    std::filesystem::copy(mCurrentProjectPtr->projectPath / "systems", path / "systems");
    std::filesystem::copy(mCurrentProjectPtr->projectPath / "components", path / "components");
    std::filesystem::copy_file(mCurrentProjectPtr->projectPath / "GameProject.json", path / "GameProject.json");
    std::filesystem::copy_file(mCurrentProjectPtr->projectPath / "keybinds.json", path / "keybinds.json");
}

void ProjectManager::Save(){
    using json = nlohmann::json;

    json project = json::object();
    project["name"] = mCurrentProjectPtr->name;
    project["default scene"] = mCurrentProjectPtr->defaultScene;

    std::ofstream fileout{mCurrentProjectPtr->projectPath / "GameProject.json"};
    fileout << project.dump(4);
    fileout.close();
}

void ProjectManager::SetDefaultScene(const std::string& newDefault) {
    mCurrentProjectPtr->defaultScene = newDefault;
}

// this is a mess since sdl uses asychronus filesystem opens
std::filesystem::path ProjectManager::FolderOpenDialogue() {
    struct DialogueData{
        std::mutex mutex;
        std::filesystem::path result;
        std::atomic<bool> finished = false;
    };
    DialogueData data;
    SDL_ShowOpenFolderDialog(
        [](void* userdata, const char* const* filelist, int filter) {
            DialogueData* data = static_cast<DialogueData*>(userdata);

            if (!filelist) {
                Logger::Log(Logger::ERROR, "SDL Folder dialog ERROR: ", SDL_GetError()); 
                data->finished.store(true);
                return;
            }

            if (filelist[0] == nullptr) {
                Logger::Log(Logger::WARNING, "Folder dialog cancelled");
                data->finished.store(true);
                return;
            }

            {
                std::unique_lock<std::mutex> lock {data->mutex};
                data->result = filelist[0];
            }

            data->finished.store(true);
        },
        &data, ServiceLocator::Get<Window>().GetNativeWindow(),
        nullptr, 
        false
    );

    while (!data.finished.load()) {
        SDL_PumpEvents();
        SDL_Delay(1);
    }

    std::unique_lock<std::mutex> lock(data.mutex);
    return data.result;
}

std::filesystem::path ProjectManager::FileOpenDialogue() {
    struct DialogueData{
        std::mutex mutex;
        std::filesystem::path result;
        std::atomic<bool> finished = false;
    };
    DialogueData data;
    SDL_ShowOpenFileDialog(
        [](void* userdata, const char* const* filelist, int filter) {
            DialogueData* data = static_cast<DialogueData*>(userdata);

            if (!filelist) {
                Logger::Log(Logger::ERROR, "SDL Folder dialog ERROR: ", SDL_GetError()); 
                data->finished.store(true);
                return;
            }

            if (filelist[0] == nullptr) {
                Logger::Log(Logger::WARNING, "Folder dialog cancelled");
                data->finished.store(true);
                return;
            }

            {
                std::unique_lock<std::mutex> lock {data->mutex};
                data->result = filelist[0];
            }

            data->finished.store(true);
        },
        &data, ServiceLocator::Get<Window>().GetNativeWindow(),
        nullptr, 0,
        nullptr, 
        false
    );

    while (!data.finished.load()) {
        SDL_PumpEvents();
        SDL_Delay(1);
    }

    std::unique_lock<std::mutex> lock(data.mutex);
    return data.result;
}