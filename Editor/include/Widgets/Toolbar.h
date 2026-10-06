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

    char nameString[128] = "";
    std::filesystem::path newProjectPath;

    RUM::AssetID play;
    RUM::AssetID pause;
};