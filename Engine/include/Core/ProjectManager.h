#pragma once

namespace RUM{
    struct Project{
        std::string name;
        std::filesystem::path projectPath;
        std::filesystem::path gameModulePath;
    };

    class ProjectManager {
    public:;

        void OpenProject(std::filesystem::path projectPath);
        void NewProject(std::filesystem::path path, std::string name);

        std::filesystem::path GetGameModulePath();

        std::filesystem::path FolderOpenDialogue();
        std::filesystem::path FileOpenDialogue();
    private:
        std::unique_ptr<Project> mCurrentProjectPtr;
    };
}