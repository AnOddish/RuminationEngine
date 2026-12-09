#include "Core/InputManager.h"
#include "Core/ProjectManager.h"
#include "Core/ServiceLocator.h"
#include "Core/Logger.h"

#include <nlohmann/json.hpp>

using namespace RUM;

void InputManager::Update() {
    int numberOfKeys = 0;
    const bool* newState = SDL_GetKeyboardState(&numberOfKeys);

    oldButtonState = buttonState;

    std::copy_n(newState, std::min<size_t>(numberOfKeys, buttonState.size()), buttonState.begin());
}

void InputManager::CreateAction(const std::string& name) {
    actions.emplace(name, std::set<SDL_Scancode>{});
}

void InputManager::DeleteAction(const std::string& name) {
    actions.erase(name);
}

void InputManager::AddButtonToAction(const std::string& action, SDL_Scancode button) {
    if (auto it = actions.find(action); it != actions.end()) {
        it->second.insert(button);
    }
}

void InputManager::RemoveButtonToAction(const std::string& action, SDL_Scancode button) {
    if (auto it = actions.find(action); it != actions.end()) {
        it->second.erase(button);
    }
}

bool InputManager::IsActionPressed(const std::string& action) {
    if (auto it = actions.find(action); it != actions.end()) { 
        for (auto key : it->second) {
            if (buttonState[key] && !oldButtonState[key]) {
                return true;
            }
        }

        return false;
    }

    return false;
}
bool InputManager::IsActionHeld(const std::string& action) {
    if (auto it = actions.find(action); it != actions.end()) {
        for (auto key : it->second) {
            if (buttonState[key] && oldButtonState[key]) {
                return true;
            }
        }
        return false;
    }

    return false;
}
bool InputManager::WasActionReleased(const std::string& action) {
    if (auto it = actions.find(action); it != actions.end()) {
        for (auto key : it->second) {
            if (!buttonState[key] && oldButtonState[key]) {
                return true;
            }
        }

        return false;
    }

    return false;
}

std::vector<std::string> InputManager::GetActionList() {
    std::vector<std::string> actionNames;
    for (auto& action : actions) {
        actionNames.push_back(action.first);
    }
    return std::move(actionNames);
}

std::vector<SDL_Scancode> InputManager::GetKeysFromAction(const std::string& action){
    if (auto it = actions.find(action); it != actions.end()) {
        std::vector<SDL_Scancode> keys;
        for (auto key : it->second) {
            keys.push_back(key);
        }
        return std::move(keys);
    }

    return {};
}

void InputManager::SaveManifest() {
    using json = nlohmann::json;

    json templateKeybind = json::object();
    templateKeybind["name"] = "";
    templateKeybind["keybinds"] = json::array();

    json list = json::array();

    for (const auto& action : GetActionList()) {
        templateKeybind["name"] = action;
        templateKeybind["keybinds"] = json::array();
        for (auto& keybind : GetKeysFromAction(action)) {
            templateKeybind["keybinds"].push_back(static_cast<int>(keybind));
                
        }
        list.push_back(templateKeybind);
    }

    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::ofstream file(projectManager.GetProjectPath() / "keybinds.json");
    file << list.dump(4);
    file.close();
}

void InputManager::LoadManifest() {
    auto& projectManager = ServiceLocator::Get<ProjectManager>();
    std::ifstream file(projectManager.GetProjectPath() / "keybinds.json");
    if (!file) {
        Logger::Log(Logger::ERROR, "Failed to open the keybinds manifest");
        return;
    }
    
    using json = nlohmann::json;
    json manifset = json::parse(file);
    for (auto& action : manifset) {
        CreateAction(action["name"]);
        for (auto& key : action["keybinds"]) {
            AddButtonToAction(action["name"], static_cast<SDL_Scancode>(key));
        }
    }
    file.close();
}