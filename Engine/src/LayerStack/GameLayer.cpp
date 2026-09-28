#include "LayerStack/GameLayer.h"

using namespace RUM;

GameLayer::GameLayer(Renderer& renderer, Scene& scene) : renderer(renderer), scene(scene) {}

void GameLayer::OnUpdate(const float& dt) {
    scene.Update(dt);
}

void GameLayer::OnRender() {
    scene.Render();
    // SDL_SetRenderDrawColor(
    //     renderer.GetRenderer(),
    //     255, 255, 255, 255
    // );

    // SDL_RenderLine(renderer.GetRenderer(), 0, 0, 1600, 720);
}