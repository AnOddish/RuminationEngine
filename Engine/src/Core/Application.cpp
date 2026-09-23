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
        windowConfig.maximised = true;
    } else {
        windowConfig.title = "Game";
        windowConfig.width = 1280;
        windowConfig.height = 720;
        windowConfig.resizable = true;
    }
    mWindowPtr = std::make_unique<Window>(windowConfig);
    mRendererPtr = std::make_unique<Renderer>(mWindowPtr->GetNativeWindow());
}

void Application::Run(){

    Logger::Shutdown();
}