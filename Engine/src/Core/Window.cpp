#include "Core/Window.h"

using namespace RUM;

Window::Window(const WindowConfig& config) {
    bool initResult = SDL_Init(SDL_INIT_VIDEO);
    if (!initResult)
        throw std::runtime_error(SDL_GetError());

    SDL_WindowFlags flags = 0;

    if (config.resizable) 
        flags |= SDL_WINDOW_RESIZABLE;

    if (config.fullScreen)
        flags |= SDL_WINDOW_FULLSCREEN;

    if (config.maximised)
        flags |= SDL_WINDOW_MAXIMIZED;

    mWindowPtr = SDL_CreateWindow(
        config.title.c_str(),
        config.width,
        config.height,
        flags
    );

    if (!mWindowPtr) 
        throw std::runtime_error(SDL_GetError());

    mWidth = config.width;
    mHeight = config.height;
}

Window::~Window() {
    SDL_DestroyWindow(mWindowPtr);
}

void Window::RenameWindow(std::string newName) {
    SDL_SetWindowTitle(mWindowPtr, newName.c_str());
    std::cout << newName << std::endl;
}