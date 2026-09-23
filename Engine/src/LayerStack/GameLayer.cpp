#include "LayerStack/GameLayer.h"

using namespace RUM;

GameLayer::GameLayer(Renderer& renderer) : renderer(renderer) {}

void GameLayer::OnRender() {
    SDL_SetRenderDrawColor(
        renderer.GetRenderer(),
        255, 255, 255, 255
    );

    SDL_RenderLine(renderer.GetRenderer(), 0, 0, 1600, 720);
}