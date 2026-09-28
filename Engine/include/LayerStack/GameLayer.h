#pragma once
#include "LayerStack/Layer.h"
#include "Core/Renderer.h"
#include "SceneManagement/Scene.h"

namespace RUM{
    class GameLayer : public Layer{
    public:
        GameLayer(Renderer& renderer, Scene& scene);

        void OnUpdate(const float& dt) override;
        void OnRender() override;
    
    private:
        Renderer& renderer;
        Scene& scene;
    };
}