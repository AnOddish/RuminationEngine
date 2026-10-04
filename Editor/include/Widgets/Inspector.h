#pragma once  

#include "Widgets/Widget.h"
#include <SceneManagement/Scene.h>
#include <Core/AssetManager.h>
#include <Lua/LuaComponentData.h>

class Inspector : public Widget {
public:
    Inspector(RUM::Scene& scene, RUM::Entity* currentEntity);

    void OnImGuiRender() override;
private:
    RUM::Scene& scene;
    RUM::Entity* selectedEntity;
    char renameBuffer[128] = "";

    void DrawAllComponents();
    void DrawComponent(entt::meta_any& component);
    void DrawComponent(RUM::LuaComponentData* data, const RUM::LuaComponentSchema& schema);
    void DrawValue(entt::meta_any& value);
    void DrawImage(RUM::AssetID& asset);
};
