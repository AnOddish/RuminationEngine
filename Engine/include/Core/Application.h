#pragma once

#include "Core/Window.h"
#include "Core/Renderer.h"
#include "Core/ImGuiContext.h"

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
        
    private:
        LayerStack mLayerStack;
        ImGuiContext mImGuiContext;

        std::unique_ptr<Window> mWindowPtr;
        std::unique_ptr<Renderer> mRendererPtr;
    };
}