#include "LayerStack/GameLayer.h"

#include "Core/ServiceLocator.h"

using namespace RUM;

void GameLayer::OnAttach() {
    mScenePtr = std::make_shared<Scene>();
    ServiceLocator::Register<Scene>(mScenePtr);
}

void GameLayer::OnUpdate(const float& dt) {
    mScenePtr->Update(dt);
}

void GameLayer::OnRender() {
    mScenePtr->Render();
}