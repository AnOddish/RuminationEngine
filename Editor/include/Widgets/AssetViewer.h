#pragma once

#include <Core/ProjectManager.h>

#include "Widget.h"

class AssetViewer : public Widget {
public:
    void OnImGuiRender() override;
private:
    std::string mLoadError;
};