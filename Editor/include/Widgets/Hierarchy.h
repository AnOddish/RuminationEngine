#pragma once
#include "Widgets/Widget.h"
#include <list>
#include <SceneManagement/ECS/Entity.h>

class Hierarchy : public Widget{
public:
    Hierarchy(RUM::Entity* selected_entity);

    void OnImGuiRender();
private:
    std::list<RUM::Entity> entities;
    RUM::Entity* selectedEntity;
    char entityNameString[128] = "";
};