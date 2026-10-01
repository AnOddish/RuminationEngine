#pragma once

#include "Widgets/Widget.h"

#include <filesystem>

class Toolbar : public Widget{
public:
    void OnImGuiRender() override;

private:
    void NewPopup();

    char nameString[128] = "";
    std::filesystem::path newProjectPath;
};