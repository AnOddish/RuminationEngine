#include "Core/ImGuiContext.h"

#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

using namespace RUM;

void RUM::ImGuiContext::Init(SDL_Window* window, SDL_Renderer* renderer) {
    mRendererPtr = renderer;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;   

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void RUM::ImGuiContext::Shutdown() {
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

void RUM::ImGuiContext::BeginFrame() {
    SDL_SetRenderDrawColor(mRendererPtr, 20, 20, 20, 255);
    SDL_RenderClear(mRendererPtr);
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    ImGui::DockSpaceOverViewport();
}

void RUM::ImGuiContext::EndFrame() {
    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(
        ImGui::GetDrawData(),
        mRendererPtr
    );
}

void RUM::ImGuiContext::ProcessEvent(const SDL_Event& event) {
    ImGui_ImplSDL3_ProcessEvent(&event);
}