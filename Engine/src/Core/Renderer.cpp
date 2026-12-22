#include "Core/Renderer.h"

#include "Core/ServiceLocator.h"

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
    if (!mInEditorMode) 
        return;
    SDL_SetRenderTarget(mRendererPtr, nullptr);
    SDL_SetRenderDrawColor(mRendererPtr, 20, 20, 20, 255);
    SDL_RenderClear(mRendererPtr);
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

void Renderer::ResizeViewport(const int& width, const int& height) {
    // a few early returns
    if (!mInEditorMode)
        return;

    if (width <= 0 || height <= 0)
        return;

    if (width == mViewportWidth &&
        height == mViewportHeight)
        return;

    SDL_DestroyTexture(mViewportTexturePtr);

    mViewportTexturePtr = SDL_CreateTexture(
        mRendererPtr,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        width,
        height
    );

    mViewportWidth = width;
    mViewportHeight = height;
}

void Renderer::DrawTexture(AssetID& asset, TransformComponent& transform) {
    SDL_Texture* texturePtr = ServiceLocator::Get<AssetManager>().GetTexture(asset);

    float width, height;
    SDL_GetTextureSize(texturePtr, &width, &height);
    glm::vec2 size = {
        width * transform.scale.x * mCameraZoom,
        height * transform.scale.y  * mCameraZoom
    };
    glm::vec2 finalPos = {
        (transform.position.x - mCameraPos.x) * mCameraZoom - size.x * 0.5f,
        (transform.position.y - mCameraPos.y) * mCameraZoom - size.y * 0.5f
    };
    SDL_FRect dst{
        finalPos.x,
        finalPos.y,
        size.x,
        size.y
    };
    SDL_RenderTextureRotated(mRendererPtr, texturePtr, nullptr, &dst, transform.rotation, nullptr, SDL_FLIP_NONE);
}
