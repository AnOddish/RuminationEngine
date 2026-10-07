#pragma once

namespace RUM{
    class ImGuiContext {
    public:
        void Init(SDL_Window* window, SDL_Renderer* renderer, bool editor);
        void Shutdown();

        void BeginFrame();
        void EndFrame();

        void ProcessEvent(const SDL_Event& event);
    
    private:
        void ApplyTheme();

        SDL_Renderer* mRendererPtr;
    };
}