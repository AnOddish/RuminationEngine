#pragma once

#include <LayerStack/Layer.h>
#include <Core/Renderer.h>

class EditorLayer : public RUM::Layer{
public:
    EditorLayer(RUM::Renderer& renderer);

    void OnImGuiRender() override;

private:
    void Viewport();

    RUM::Renderer& renderer;
};