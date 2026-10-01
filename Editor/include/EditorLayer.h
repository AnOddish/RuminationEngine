#pragma once

#include <memory>
#include <LayerStack/Layer.h>
#include <Core/Renderer.h>
#include <Core/ProjectManager.h>
#include <SceneManagement/Scene.h>
#include <SceneManagement/ECS/Entity.h>
#include "Widgets/Widget.h"

class EditorLayer : public RUM::Layer{
public:
    EditorLayer(RUM::Scene& scene);

    void OnAttach() override;
    void OnImGuiRender() override;

private:
    RUM::Scene& scene;
    std::vector<std::unique_ptr<Widget>> mWidgets;
    RUM::Entity selectedEntity;
};