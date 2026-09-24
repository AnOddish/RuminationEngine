#pragma once

#include <LayerStack/Layer.h>
#include <Core/Renderer.h>
#include <Core/ProjectManager.h>
#include <Core/ProjectManager.h>

class EditorLayer : public RUM::Layer{
public:
    EditorLayer(RUM::Renderer& renderer, RUM::ProjectManager& projectManager);

    void OnImGuiRender() override;

private:
    void Viewport();
    void Toolbar();

    void NewPopup();

    RUM::Renderer& renderer;
    RUM::ProjectManager& projectManager;
    char nameString[128] = "";
    std::filesystem::path newProjectPath;

};