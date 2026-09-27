#pragma once

#include <Core/ProjectManager.h>

#include "Widget.h"

class AssetViewer : public Widget {
public:
    AssetViewer(RUM::ProjectManager& projectManager);
    void OnImGuiRender() override;

private:
    RUM::ProjectManager& projectManager;
};