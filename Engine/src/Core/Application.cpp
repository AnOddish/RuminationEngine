#include "Core/Application.h"

#include <iostream>

#include "Core/Logger.h"

#include "Core/ServiceLocator.h"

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
    mWindowPtr = std::make_shared<Window>(windowConfig);
    ServiceLocator::Register<Window>(mWindowPtr);

    mInputManagerPtr = std::make_shared<InputManager>();
    ServiceLocator::Register<InputManager>(mInputManagerPtr);

    mRendererPtr = std::make_shared<Renderer>(mWindowPtr->GetNativeWindow(), mType == Type::EDITOR);
    ServiceLocator::Register<Renderer>(mRendererPtr);

    mProjectManagerPtr = std::make_shared<ProjectManager>();
    ServiceLocator::Register<ProjectManager>(mProjectManagerPtr);

    mImGuiContext.Init(mWindowPtr->GetNativeWindow(), mRendererPtr->GetRenderer(), mType == Type::EDITOR);

    mTimeManagerPtr = std::make_shared<TimeManager>();
    ServiceLocator::Register<TimeManager>(mTimeManagerPtr);

    mAssetManagerPtr = std::make_shared<AssetManager>();
    ServiceLocator::Register<AssetManager>(mAssetManagerPtr);

    mLuaContextPtr = std::make_shared<LuaContext>();
    ServiceLocator::Register<LuaContext>(mLuaContextPtr);

    mPhysicsServicePtr = std::make_shared<PhysicsService>();
    ServiceLocator::Register<PhysicsService>(mPhysicsServicePtr);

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
        mInputManagerPtr->Update();

        mTimeManagerPtr->Update();
        float dt = mTimeManagerPtr->GetDeltaTime();

        for (auto& layer : mLayerStack) {
            layer->OnUpdate(dt);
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
    mLayerStack.Clear();
    mImGuiContext.Shutdown();
    Logger::Shutdown();
}

void Application::PushLayer(std::unique_ptr<Layer> layer) {
    mLayerStack.PushLayer(std::move(layer));
}