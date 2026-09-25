#pragma once
#include "Widgets/Widget.h"
#include <list>
#include <SceneManagement/Scene.h>
#include <SceneManagement/Components.h>

class Hierarchy : public Widget{
public:
    Hierarchy(RUM::Scene& scene, entt::entity* selected_entity);

    void OnImGuiRender();
private:
    RUM::Scene& scene;
    std::list<entt::entity> entities;
    entt::entity* selectedEntity;
    char entityNameString[128] = "";
};