#pragma once
#include "LayerStack/Layer.h"
#include "Core/Renderer.h"
#include "SceneManagement/SceneManager.h"

namespace RUM{
    class GameLayer : public Layer{
    public:
        void OnAttach() override;

        void OnUpdate(const float& dt) override;
        void OnRender() override;
    
    private:
        std::shared_ptr<SceneManager> mSceneManagerPtr;
    };
}