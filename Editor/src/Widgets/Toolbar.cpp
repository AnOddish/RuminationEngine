#include "Widgets/Toolbar.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>

void Toolbar::OnImGuiRender() {
    bool newProjectMenu = false;
    if (ImGui::BeginMainMenuBar()){
        if (ImGui::BeginMenu("File")) {
            if(ImGui::MenuItem("New")) {
                newProjectMenu = true;
            }
            if(ImGui::MenuItem("Open")) {
                auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
                auto project = projectManager.FolderOpenDialogue();
                projectManager.OpenProject(project);
            }


            ImGui::EndMenu();
        }

        ImGui::EndMainMenuBar();
    }

    if (newProjectMenu) {
        ImGui::OpenPopup("New Project");
    }
    NewPopup();
}

void Toolbar::NewPopup() {
    bool unused_open = true;
    if (ImGui::BeginPopupModal("New Project", &unused_open)) {
        auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
        ImGui::Text("Project Name: ");
        ImGui::SameLine();
        ImGui::InputTextWithHint("##", "Enter Project Name", nameString, sizeof(nameString));
        if (ImGui::Button("Select project location")){
            newProjectPath = projectManager.FolderOpenDialogue();
            // open dialog
        }

        ImGui::Separator();
        if (ImGui::Button("Submit"))
        {
            projectManager.NewProject(newProjectPath, nameString);
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}