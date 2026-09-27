#pragma once  

#include "Widgets/Widget.h"
#include <SceneManagement/Scene.h>
#include <Core/AssetManager.h>

class Inspector : public Widget {
public:
    Inspector(RUM::Scene& scene, entt::entity* currentEntity);

    void OnImGuiRender() override;
private:
    RUM::Scene& scene;
    entt::entity* selectedEntity;
    char renameBuffer[128] = "";

    void DrawAllComponents();
    void DrawComponent(entt::meta_any& component);
    void DrawValue(entt::id_type id, entt::meta_data data, entt::meta_any& value);
    void DrawImage(RUM::AssetID& asset);
};