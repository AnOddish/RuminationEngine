#include "Core/ImGuiContext.h"

#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

using namespace RUM;

void RUM::ImGuiContext::Init(SDL_Window* window, SDL_Renderer* renderer, bool editor) {
    mRendererPtr = renderer;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    if (editor) {
        io.Fonts->AddFontFromFileTTF("./assets/fonts/Inconsolata.ttf", 15.f);
    }

    ApplyTheme();

    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;   

    //ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    //ImGui_ImplSDLRenderer3_Init(renderer);
}

void RUM::ImGuiContext::Shutdown() {
    //ImGui_ImplSDLRenderer3_Shutdown();
    //ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void RUM::ImGuiContext::BeginFrame() {
    //ImGui_ImplSDLRenderer3_NewFrame();
    //ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::DockSpaceOverViewport();
}

void RUM::ImGuiContext::EndFrame() {
    ImGui::Render();
    //ImGui_ImplSDLRenderer3_RenderDrawData(
    //    ImGui::GetDrawData(),
    //    mRendererPtr
    //);
}

void RUM::ImGuiContext::ProcessEvent(const SDL_Event& event) {
    //ImGui_ImplSDL3_ProcessEvent(&event);
}

void RUM::ImGuiContext::ApplyTheme() {
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colour = style.Colors;

    const auto rgb = [](int r, int g, int b, float a = 1.0f) {
        return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a);
    };

    colour[ImGuiCol_Text]             = rgb(229, 228, 235);
    colour[ImGuiCol_TextDisabled]     = rgb(170, 169, 181);
    colour[ImGuiCol_WindowBg]         = rgb(26, 27, 34);
    colour[ImGuiCol_ChildBg]          = rgb(34, 35, 43);
    colour[ImGuiCol_PopupBg]          = rgb(34, 35, 43);
    colour[ImGuiCol_Border]           = rgb(57, 57, 67);

    colour[ImGuiCol_FrameBg]          = rgb(41, 42, 52);
    colour[ImGuiCol_FrameBgHovered]   = rgb(54, 54, 69);
    colour[ImGuiCol_FrameBgActive]    = rgb(64, 63, 82);

    colour[ImGuiCol_TitleBg]          = rgb(30, 31, 39);
    colour[ImGuiCol_TitleBgActive]    = rgb(34, 35, 43);
    colour[ImGuiCol_MenuBarBg]        = rgb(34, 35, 43);

    colour[ImGuiCol_Button]           = rgb(48, 48, 63);
    colour[ImGuiCol_ButtonHovered]    = rgb(61, 60, 79);
    colour[ImGuiCol_ButtonActive]     = rgb(75, 73, 96);
    colour[ImGuiCol_Header]           = rgb(48, 48, 63);
    colour[ImGuiCol_HeaderHovered]    = rgb(61, 60, 79);
    colour[ImGuiCol_HeaderActive]     = rgb(75, 73, 96);

    colour[ImGuiCol_CheckMark]        = rgb(176, 172, 203);
    colour[ImGuiCol_SliderGrab]       = rgb(135, 132, 168);
    colour[ImGuiCol_SliderGrabActive] = rgb(176, 172, 203);

    colour[ImGuiCol_Tab]                 = rgb(43, 43, 47);
    colour[ImGuiCol_TabDimmed]           = rgb(43, 43, 47);
    colour[ImGuiCol_TabSelected]         = rgb(48, 48, 63);
    colour[ImGuiCol_TabDimmedSelected]   = rgb(43, 43, 47);
    colour[ImGuiCol_TabHovered]          = rgb(61, 60, 79);

    style.WindowRounding    = 6.0f;
    style.ChildRounding     = 5.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 5.0f;
    style.ScrollbarRounding = 8.0f;
    style.TabRounding       = 4.0f;
    style.FramePadding      = ImVec2(8.0f, 5.0f);
    style.ItemSpacing       = ImVec2(8.0f, 6.0f);
}