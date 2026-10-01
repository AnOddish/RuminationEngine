#pragma once

#include "Core/Window.h"
#include "Core/Renderer.h"
#include "Core/ImGuiContext.h"
#include "Core/ProjectManager.h"
#include "Core/AssetManager.h"
#include "Lua/LuaContext.h"
#include "SceneManagement/Scene.h"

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

        Scene& GetScene() {
            return *mScenePtr.get();
        }

        void PushLayer(std::unique_ptr<Layer> layer);
        
    private:
        LayerStack mLayerStack;
        ImGuiContext mImGuiContext;
        std::shared_ptr<ProjectManager> mProjectManagerPtr;

        std::shared_ptr<Window> mWindowPtr;
        std::shared_ptr<Renderer> mRendererPtr;
        std::shared_ptr<Scene> mScenePtr;
        std::shared_ptr<AssetManager> mAssetManagerPtr;
        std::shared_ptr<LuaContext> mLuaContextPtr;
    };
}