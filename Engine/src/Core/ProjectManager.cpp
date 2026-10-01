#include "Core/ProjectManager.h"
#include "Core/Logger.h"

#include <nlohmann/json.hpp>
#include <fstream>

#include "Core/ServiceLocator.h"
#include "Core/Window.h"

using namespace RUM;

void ProjectManager::OpenProject(std::filesystem::path projectPath) {
    using json = nlohmann::json;

    json projectFile;

    std::ifstream fileIn{projectPath / "GameProject.json"};
    projectFile << fileIn;
    fileIn.close();
    
    std::string name = projectFile["name"];
    ServiceLocator::Get<Window>().RenameWindow(name);
    mCurrentProjectPtr = std::make_unique<Project>(
        name,
        projectPath
    );
}

void ProjectManager::NewProject(std::filesystem::path path, std::string name) {
    std::filesystem::create_directory(path / "assets");
    std::filesystem::create_directory(path / "scenes");
    std::filesystem::create_directory(path / "scripts");
    using json = nlohmann::json;

    json projectFile = json::parse(R"(
        {
            "name": "hello"
        }
    )");
    projectFile["name"] = name;

    std::ofstream projectFileOut(path / "GameProject.json");
    projectFileOut << projectFile;
    projectFileOut.close();

    ServiceLocator::Get<Window>().RenameWindow("Rumination Editor: " + name);
    mCurrentProjectPtr = std::make_unique<Project>(
        name,
        path
    );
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