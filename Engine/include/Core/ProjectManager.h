#pragma once

#include "Core/Window.h"

namespace RUM{
    struct Project{
        std::string name;
        std::filesystem::path projectPath;
    };

    class ProjectManager {
    public:
        ProjectManager() {};
        ProjectManager(Window* window);

        void OpenProject(std::filesystem::path projectPath);
        void NewProject(std::filesystem::path path, std::string name);

        std::filesystem::path FolderOpenDialogue();
        std::filesystem::path FileOpenDialogue();
    private:
        std::unique_ptr<Project> mCurrentProjectPtr;

        Window* windowPtr;
    };
}