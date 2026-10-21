#include "Widgets/Toolbar.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>
#include <Core/TimeManager.h>

#include <iostream>

Toolbar::Toolbar(){
    auto& assetMananger = RUM::ServiceLocator::Get<RUM::AssetManager>();

    play = assetMananger.ImportEditorTexture("./assets/icons/play.png");
    pause = assetMananger.ImportEditorTexture("./assets/icons/pause.png");
}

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
            if (ImGui::MenuItem("Export")) {
                auto& projectManager = RUM::ServiceLocator::Get<RUM::ProjectManager>();
                auto exportLocation = projectManager.FolderOpenDialogue();
                projectManager.Export(exportLocation);
            }
            if (ImGui::MenuItem("Save")){
                auto& assetManager = RUM::ServiceLocator::Get<RUM::AssetManager>();
                assetManager.SaveManifest();
            }

            ImGui::EndMenu();
        }
        const bool isPaused = RUM::ServiceLocator::Get<RUM::TimeManager>().GetPausedState();
        auto image = isPaused ? play : pause;
        if (ImGui::ImageButton("##pauseButton", RUM::ServiceLocator::Get<RUM::AssetManager>().GetTexture(image), {20.f, 20.f})) {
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