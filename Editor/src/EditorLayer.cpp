#include "EditorLayer.h"

#include <imgui.h>

#include <Core/Logger.h>

EditorLayer::EditorLayer(RUM::Renderer& renderer, RUM::ProjectManager& projectManager) : renderer(renderer), projectManager(projectManager) {}

void EditorLayer::OnImGuiRender(){
    Toolbar();
    Viewport();
}

void EditorLayer::Viewport() {
    ImGui::Begin("Viewport");
    ImVec2 size = ImGui::GetContentRegionAvail();
    renderer.ResizeViewport(static_cast<int>(size.x), static_cast<int>(size.y));
    ImGui::Image(
        renderer.GetViewportTexture(),
        size
    );
    ImGui::End();
}

void EditorLayer::Toolbar(){
    bool newProjectMenu = false;
    if (ImGui::BeginMainMenuBar()){
        if (ImGui::BeginMenu("File")) {
            if(ImGui::MenuItem("New")) {
                newProjectMenu = true;
            }
            if(ImGui::MenuItem("Open")) {
                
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

void EditorLayer::NewPopup(){
    bool unused_open = true;
    if (ImGui::BeginPopupModal("New Project", &unused_open)) {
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
            RUM::Logger::Log(RUM::Logger::LOG, "{}", newProjectPath.string());
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}