#pragma once

namespace RUM
{
    struct WindowConfig {
        std::string title;
        int width;
        int height;
        bool resizable;
        bool maximised;
        bool fullScreen;
    };

    class Window{
    public:
        Window(const WindowConfig& config);
        ~Window();

        SDL_Window* GetNativeWindow() const {
            return mWindowPtr;
        }

        int GetWidth() const {
            return mWidth;
        }

        int GetHeight() const {
            return mHeight;
        }
    
    private:
        SDL_Window* mWindowPtr;
        int mWidth, mHeight;
    };
}
