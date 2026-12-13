#pragma once

#include "Widgets/Widget.h"

#include <filesystem>

#include <Core/AssetManager.h>

class Toolbar : public Widget{
public:
    Toolbar();
    void OnImGuiRender() override;

private:
    void NewPopup();
    void OpenActionManager();

    char nameString[128] = "";
    char actionString[128] = "";
    std::filesystem::path newProjectPath;
    char lastButtonPressed[128] = "";
    int selectedAction = -1;

    RUM::AssetID play;
    RUM::AssetID pause;
};