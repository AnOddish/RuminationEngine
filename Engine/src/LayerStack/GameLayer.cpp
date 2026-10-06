#include "LayerStack/GameLayer.h"

#include "Core/ServiceLocator.h"

#include "Core/TimeManager.h"

using namespace RUM;

void GameLayer::OnAttach() {
    mScenePtr = std::make_shared<Scene>();
    ServiceLocator::Register<Scene>(mScenePtr);
}

void GameLayer::OnUpdate(const float& dt) {
    if (!ServiceLocator::Get<TimeManager>().GetPausedState()){
        mScenePtr->Update(dt);
    }
}

void GameLayer::OnRender() {
    mScenePtr->Render();
}