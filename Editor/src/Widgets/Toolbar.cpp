#include "Widgets/Toolbar.h"

#include <Core/ServiceLocator.h>
#include <Core/ProjectManager.h>
#include <Core/TimeManager.h>
#include <Core/InputManager.h>
#include <SceneManagement/SceneManager.h>

Toolbar::Toolbar(){
    auto& assetMananger = RUM::ServiceLocator::Get<RUM::AssetManager>();

    play = assetMananger.ImportEditorTexture("./assets/icons/play.png");
    pause = assetMananger.ImportEditorTexture("./assets/icons/pause.png");
}

void Toolbar::OnImGuiRender() {
    bool newProjectMenu = false;
    bool openInputManager = false;
    bool newScene = false;
    bool openScene = false;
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
                RUM::ServiceLocator::Get<RUM::AssetManager>().SaveManifest();
                RUM::ServiceLocator::Get<RUM::InputManager>().SaveManifest();
                RUM::ServiceLocator::Get<RUM::SceneManager>().SaveSceneManifest();
                RUM::ServiceLocator::Get<RUM::ProjectManager>().Save();
            }
            ImGui::EndMenu();

        }
        if (ImGui::BeginMenu("Scene Management")) {
            auto* scene = RUM::ServiceLocator::Get<RUM::SceneManager>().GetCurrentScene();
            if (ImGui::MenuItem("New")) {
                newScene = true;
            }
            if (ImGui::MenuItem("Open")) {
                openScene = true;
            }
            if (ImGui::MenuItem("Save")){
                scene->Save();
            }
            if (ImGui::MenuItem("Set Current as Default")){
                auto& sceneName = RUM::ServiceLocator::Get<RUM::SceneManager>().GetSceneName();
                RUM::ServiceLocator::Get<RUM::ProjectManager>().SetDefaultScene(sceneName);
            }

            ImGui::EndMenu();
        }

        if (ImGui::MenuItem("Input Manager")) {
            openInputManager = true;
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

    if (openInputManager) {
        ImGui::OpenPopup("Input Manager");
    }
    if (newScene) {
        ImGui::OpenPopup("New Scene");
    }

    if (openScene) {
        ImGui::OpenPopup("Open Scene");
    }
    NewPopup();
    OpenActionManager();
    SceneManagement();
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

void Toolbar::OpenActionManager() {
    bool unused_open = true;
    auto& inputManager = RUM::ServiceLocator::Get<RUM::InputManager>();
    if (ImGui::BeginPopupModal("Input Manager", &unused_open)) {
        auto actions = inputManager.GetActionList();

        ImGui::SeparatorText("Action List");
        ImGui::SameLine();
        if (ImGui::Button("Add Action")) {
            ImGui::OpenPopup("Action Add");
        }
        ImGui::BeginChild("Action List", ImVec2(200, 0), ImGuiChildFlags_Borders);
        if (actions.empty()) {
            ImGui::TextDisabled("No Actions Created!");
        } else {
            for (int i = 0; i < actions.size(); i++) {
                ImGui::PushID(i);

                float buttonWidth = ImGui::GetFrameHeight();
                float spacing = ImGui::GetStyle().ItemSpacing.x;
                float selectableWidth =  ImGui::GetContentRegionAvail().x - buttonWidth - spacing;

                if (ImGui::Selectable(actions[i].c_str(), selectedAction == i, ImGuiSelectableFlags_NoAutoClosePopups, ImVec2(selectableWidth, 0.f))) {
                    selectedAction = i;
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("X")){
                    if (selectedAction == i) {
                        selectedAction = -1;
                    }
                    inputManager.DeleteAction(actions[i]);
                }
                ImGui::PopID();
            }
        }
        ImGui::EndChild();
        ImGui::SameLine();
        ImGui::BeginChild("Edit Action", ImVec2(0, 0), ImGuiChildFlags_Borders);
        if (selectedAction != -1) {
            auto binds = inputManager.GetKeysFromAction(actions[selectedAction]);
            ImGui::SeparatorText(actions[selectedAction].c_str());
            ImGui::SameLine();
            if (ImGui::Button("Add Bind")) {
                ImGui::OpenPopup("Add KeyBind");
            }
            ImGui::SameLine();
            if (ImGui::Button("Delete")){
                inputManager.DeleteAction(actions[selectedAction]);
                selectedAction = -1;
            }

            for (auto bind : binds) {
                const char* name = SDL_GetScancodeName(static_cast<SDL_Scancode>(bind));
                ImGui::BulletText("%s", name);
                ImGui::SameLine();
                std::string buttonName = "X##" + std::string(name);
                if (ImGui::SmallButton(buttonName.c_str())) {
                    inputManager.RemoveButtonToAction(actions[selectedAction], bind);
                }
            }
        } else {
            ImGui::SeparatorText("No Action Selected");
        }

        if (ImGui::BeginPopup("Add KeyBind")) {
            ImGui::SeparatorText("Add Keybind");
            ImGui::Text("Press a key (escape to cancel)");
            int numKeys = 0;
            const bool* state = SDL_GetKeyboardState(&numKeys);

            for (int i = 0; i < numKeys; i++) {
                if (!state[i]) continue;

                if (i != SDL_SCANCODE_ESCAPE){
                    SDL_Scancode code = static_cast<SDL_Scancode>(i);
                    inputManager.AddButtonToAction(actions[selectedAction], code);
                }
                ImGui::CloseCurrentPopup();
                break;
            }
            ImGui::EndPopup();
        }
        ImGui::EndChild();
        if (ImGui::BeginPopup("Action Add")) {
            ImGui::SeparatorText("Action Name");
            ImGui::InputTextWithHint("##ActionCreate", "Action Name goes here", actionString, sizeof(actionString));
            if(ImGui::Button("Create")) {
                inputManager.CreateAction(std::string(actionString));
                actionString[0] = '\0';
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if(ImGui::Button("Cancel")) {
                actionString[0] = '\0';
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
        ImGui::EndPopup();
    }
}

void Toolbar::SceneManagement(){
    auto& sceneManager = RUM::ServiceLocator::Get<RUM::SceneManager>();
    if (ImGui::BeginPopupModal("New Scene")){
        ImGui::SeparatorText("Scene Name Name");
        ImGui::InputTextWithHint("##SceneCreate", "Scene name goes here!", sceneString, sizeof(sceneString));
        if(ImGui::Button("Create")) {
            sceneManager.GetCurrentScene()->Save();
            sceneManager.CreateScene(std::string{sceneString});
            sceneManager.SetActiveScene(std::string{sceneString});
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if(ImGui::Button("Cancel")) {
            sceneString[0] = '\0';
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    if (ImGui::BeginPopupModal("Open Scene")){
        auto scenes = sceneManager.GetSceneNames();
        ImGui::SeparatorText("Select a scene");

        for (const auto& name : scenes) {
            if (ImGui::Selectable(name.c_str())){
                sceneManager.GetCurrentScene()->Save();
                sceneManager.SetActiveScene(name);
            }
        }

        if (ImGui::Button("Cancel")){
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}