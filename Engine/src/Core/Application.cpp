#include "Core/Application.h"

#include <iostream>

#include "Core/Logger.h"

using namespace RUM;

Application::Application(Type type) : mType(type) {
    Logger::Init();

    WindowConfig windowConfig;
    if (mType == Type::EDITOR) {
        windowConfig.title = "Rumination Editor";
        windowConfig.width = 1600;
        windowConfig.height = 900;
        windowConfig.resizable = true;
    } else {
        windowConfig.title = "Game";
        windowConfig.width = 1280;
        windowConfig.height = 720;
        windowConfig.resizable = true;
    }
    mWindowPtr = std::make_unique<Window>(windowConfig);
    mRendererPtr = std::make_unique<Renderer>(mWindowPtr->GetNativeWindow(), mType == Type::EDITOR);
    mProjectManager = ProjectManager(mWindowPtr.get());

    mImGuiContext.Init(mWindowPtr->GetNativeWindow(), mRendererPtr->GetRenderer());

    mScenePtr = std::make_unique<Scene>(GetRenderer());

    mAssetManagerPtr = std::make_unique<AssetManager>(GetRenderer());
    mAssetManagerPtr->RegisterInstance(mAssetManagerPtr.get());

    mLuaContextPtr = std::make_unique<LuaContext>();
}

void Application::Run(){
    bool quit = false;

    SDL_Event event;
    while (!quit) {
        while (SDL_PollEvent(&event)){
            mImGuiContext.ProcessEvent(event);
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
        }

        for (auto& layer : mLayerStack) {
            layer->OnUpdate(0.f);
        }

        mRendererPtr->BeginFrame();
        for (auto& layer : mLayerStack) {
            layer->OnRender();
        }
        mRendererPtr->EndFrame();

        if (mType == Type::EDITOR) {
            mImGuiContext.BeginFrame();
            for (auto& layer : mLayerStack) {
                layer->OnImGuiRender();
            }
            mImGuiContext.EndFrame();
        }
        mRendererPtr->Present();
    }

    mImGuiContext.Shutdown();
    Logger::Shutdown();
}

void Application::PushLayer(std::unique_ptr<Layer> layer) {
    mLayerStack.PushLayer(std::move(layer));
}