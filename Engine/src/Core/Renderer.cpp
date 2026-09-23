#include "Core/Renderer.h"

using namespace RUM;

Renderer::Renderer(SDL_Window* window, const bool& editorMode) {
    mRendererPtr = SDL_CreateRenderer(window, NULL);
    if (!mRendererPtr){
        throw std::runtime_error(SDL_GetError());
    }

    if (editorMode) {
        mViewportTexturePtr = SDL_CreateTexture(
            mRendererPtr,
            SDL_PIXELFORMAT_RGBA8888,
            SDL_TEXTUREACCESS_TARGET,
            1280,
            720
        );
        mViewportWidth = 1280;
        mViewportHeight = 720;
        mInEditorMode = true;
    }
}

void Renderer::BeginFrame() {
    // no ifs needed here since mViewTexturePtr defaults to nullptr
    SDL_SetRenderTarget(mRendererPtr, mViewportTexturePtr);
    SDL_SetRenderDrawColor(mRendererPtr, 20, 20, 20, 255);
    SDL_RenderClear(mRendererPtr);
}
void Renderer::EndFrame() {
    if (mInEditorMode){
        SDL_SetRenderTarget(mRendererPtr, nullptr);
    }
}

void Renderer::Present() {
    SDL_RenderPresent(mRendererPtr);
}

Renderer::~Renderer() {
    SDL_DestroyRenderer(mRendererPtr);
    if (mInEditorMode) {
        SDL_DestroyTexture(mViewportTexturePtr);
    }
}