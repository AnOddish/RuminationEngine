#pragma once
#include "Widgets/Widget.h"
#include <list>
#include <SceneManagement/Scene.h>
#include <SceneManagement/ECS/Entity.h>

class Hierarchy : public Widget{
public:
    Hierarchy(RUM::Scene& scene, RUM::Entity* selected_entity);

    void OnImGuiRender();
private:
    RUM::Scene& scene;
    std::list<RUM::Entity> entities;
    RUM::Entity* selectedEntity;
    char entityNameString[128] = "";
};