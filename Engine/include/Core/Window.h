#pragma once

namespace RUM
{
    struct WindowConfig {
        std::string title;
        int width = 0;
        int height = 0;
        bool resizable = false;
        bool maximised = false;
        bool fullScreen = false;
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

        void RenameWindow(std::string newName);
    
    private:
        SDL_Window* mWindowPtr;
        int mWidth, mHeight;
    };
}
