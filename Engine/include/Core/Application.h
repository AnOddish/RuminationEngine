#pragma once

#include "Core/Window.h"
#include "Core/Renderer.h"
#include "Core/ImGuiContext.h"
#include "Core/ProjectManager.h"
#include "Core/AssetManager.h"
#include "Core/TimeManager.h"
#include "Core/InputManager.h"
#include "Physics/PhysicsService.h"

#include "Lua/LuaContext.h"

#include "LayerStack/LayerStack.h"

namespace RUM{

    class Application{
    public:
        enum class Type {
            RUNTIME,
            EDITOR,
        };

        Application(Type type);

        void Run();
    protected:
        Type mType;

        void PushLayer(std::unique_ptr<Layer> layer);
        
    private:
        // Keep the Lua state alive until after scenes destroy their Lua systems.
        std::shared_ptr<LuaContext> mLuaContextPtr;
        LayerStack mLayerStack;
        ImGuiContext mImGuiContext;
        std::shared_ptr<TimeManager> mTimeManagerPtr;
        std::shared_ptr<ProjectManager> mProjectManagerPtr;
        std::shared_ptr<PhysicsService> mPhysicsServicePtr;

        std::shared_ptr<Window> mWindowPtr;
        std::shared_ptr<Renderer> mRendererPtr;
        std::shared_ptr<AssetManager> mAssetManagerPtr;
        std::shared_ptr<InputManager> mInputManagerPtr;
    };
}
