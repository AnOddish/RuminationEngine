#pragma once  

#include "Widgets/Widget.h"
#include <SceneManagement/Scene.h>

class Inspector : public Widget {
public:
    Inspector(RUM::Scene& scene, entt::entity* currentEntity);

    void OnImGuiRender() override;
private:
    RUM::Scene& scene;
    entt::entity* selectedEntity;
    char renameBuffer[128] = "";
};