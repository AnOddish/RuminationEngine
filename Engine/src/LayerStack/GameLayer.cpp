#include "LayerStack/GameLayer.h"

#include "Core/ServiceLocator.h"

#include "Core/TimeManager.h"

using namespace RUM;

void GameLayer::OnAttach() {
    mSceneManagerPtr = std::make_shared<SceneManager>();
    ServiceLocator::Register<SceneManager>(mSceneManagerPtr);
}

void GameLayer::OnUpdate(const float& dt) {
    if (!ServiceLocator::Get<TimeManager>().GetPausedState()){
        mSceneManagerPtr->GetCurrentScene()->Update(dt);
    }
}

void GameLayer::OnRender() {
    mSceneManagerPtr->GetCurrentScene()->Render();
}