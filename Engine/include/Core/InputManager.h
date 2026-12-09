#pragma once

#include <set>

namespace RUM{
    class InputManager{
    public:
        void Update();

        void CreateAction(const std::string& name);
        void DeleteAction(const std::string& name);

        void AddButtonToAction(const std::string& action, SDL_Scancode button);
        void RemoveButtonToAction(const std::string& action, SDL_Scancode button);

        bool IsActionPressed(const std::string& action);
        bool IsActionHeld(const std::string& action);
        bool WasActionReleased(const std::string& action);

        std::vector<std::string> GetActionList();
        std::vector<SDL_Scancode> GetKeysFromAction(const std::string& action);

        void SaveManifest();
        void LoadManifest();
        
    private:
        std::array<bool, SDL_SCANCODE_COUNT> buttonState;
        std::array<bool, SDL_SCANCODE_COUNT> oldButtonState;
        std::map<std::string, std::set<SDL_Scancode>> actions;
    };
}