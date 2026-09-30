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

        Renderer& GetRenderer() {
            return *mRendererPtr.get();
        }
        ProjectManager& GetProjectManager() {
            return mProjectManager;
        }

        Scene& GetScene() {
            return *mScenePtr.get();
        }

        void PushLayer(std::unique_ptr<Layer> layer);
        
    private:
        LayerStack mLayerStack;
        ImGuiContext mImGuiContext;
        ProjectManager mProjectManager;

        std::unique_ptr<Window> mWindowPtr;
        std::unique_ptr<Renderer> mRendererPtr;
        std::unique_ptr<Scene> mScenePtr;
        std::unique_ptr<AssetManager> mAssetManagerPtr;
        std::unique_ptr<LuaContext> mLuaContextPtr;
    };
}