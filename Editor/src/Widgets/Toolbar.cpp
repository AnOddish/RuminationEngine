#include "Widgets/Toolbar.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>
#include <Core/TimeManager.h>

#include <iostream>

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
        const bool isPaused = RUM::ServiceLocator::Get<RUM::TimeManager>().GetPausedState();
        const char* label = isPaused ? "⏸##Pause" : "▶##Play";
        const float buttonWidth = ImGui::CalcTextSize(label).x + ImGui::GetStyle().FramePadding.x * 2.0f;
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - buttonWidth) * 0.5f);
        if (ImGui::Button(label)) {
            if (isPaused){
                RUM::ServiceLocator::Get<RUM::TimeManager>().Resume();
            }else {
                RUM::ServiceLocator::Get<RUM::TimeManager>().Pause();
            }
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