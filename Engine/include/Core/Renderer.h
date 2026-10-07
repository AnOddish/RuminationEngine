#pragma once

#include "Core/AssetManager.h"
#include "SceneManagement/ECS/Components.h"

namespace RUM{
    class Renderer{
    public:
        Renderer(SDL_Window* window, const bool& editorMode);
        ~Renderer();

        void BeginFrame();
        void EndFrame();
        void Present();

        void ResizeViewport(const int& width, const int& height);

        void DrawTexture(AssetID& asset, TransformComponent& transform);

        SDL_Renderer* GetRenderer() const {
            return mRendererPtr;
        }

        SDL_Texture* GetViewportTexture() const {
            return mViewportTexturePtr;
        }
    private:
        SDL_Renderer* mRendererPtr;
        SDL_Texture* mViewportTexturePtr = nullptr;

        int mViewportWidth = 0;
        int mViewportHeight = 0;
        bool mInEditorMode = false;
    };

}