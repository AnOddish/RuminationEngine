#pragma once

#include <memory>
#include <LayerStack/Layer.h>
#include <Core/Renderer.h>
#include <Core/ProjectManager.h>
#include <Core/ProjectManager.h>
#include "Widgets/Widget.h"

class EditorLayer : public RUM::Layer{
public:
    EditorLayer(RUM::Renderer& renderer, RUM::ProjectManager& projectManager);

    void OnAttach() override;
    void OnImGuiRender() override;

private:


    RUM::Renderer& renderer;
    RUM::ProjectManager& projectManager;
    std::vector<std::unique_ptr<Widget>> mWidgets;

};