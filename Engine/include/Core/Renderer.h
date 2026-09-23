#pragma once

namespace RUM{
    class Renderer{
    public:
        Renderer(SDL_Window* window, const bool& editorMode);
        ~Renderer();
        

        void ResizeViewport(const int& width, const int& height);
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