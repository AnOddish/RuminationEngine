#pragma once

namespace RUM{
    struct Project{
        std::string name;
        std::filesystem::path projectPath;
        std::string defaultScene;
    };

    class ProjectManager {
    public:;

        const std::string GetProjectName() const {
            if (!mCurrentProjectPtr) {
                return "";
            }

            return mCurrentProjectPtr->name;
        }

        void OpenProject(std::filesystem::path projectPath);
        void NewProject(std::filesystem::path path, std::string name);
        void Export(std::filesystem::path path);
        void Save();

        void SetDefaultScene(const std::string& newDefualt);

        std::filesystem::path FolderOpenDialogue();
        std::filesystem::path FileOpenDialogue();

        std::filesystem::path GetProjectPath() const {
            if (!mCurrentProjectPtr) {
                return {};
            }
            return mCurrentProjectPtr->projectPath;
        }
    private:
        std::unique_ptr<Project> mCurrentProjectPtr;
    };
}