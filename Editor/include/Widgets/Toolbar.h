#pragma once

#include "Widgets/Widget.h"

#include <Core/ProjectManager.h>
#include <filesystem>

class Toolbar : public Widget{
public:
    Toolbar(RUM::ProjectManager& projectManager);

    void OnImGuiRender() override;

private:
    void NewPopup();


    RUM::ProjectManager& projectManager;
    char nameString[128] = "";
    std::filesystem::path newProjectPath;
};