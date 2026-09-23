#pragma once
#include "LayerStack/Layer.h"
#include "Core/Renderer.h"

namespace RUM{
    class GameLayer : public Layer{
    public:
        GameLayer(Renderer& renderer);

        void OnRender() override;
    
    private:
        Renderer& renderer;
    };
}