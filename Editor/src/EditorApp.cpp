#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>
#include <Core/ServiceLocator.h>

#include <SceneManagement/SceneManager.h>

#include "EditorLayer.h"

class EditorApp : public RUM::Application {
public:
    EditorApp(Application::Type type) : Application(type){
        PushLayer(std::make_unique<RUM::GameLayer>());
        
        auto& sceneManager = RUM::ServiceLocator::Get<RUM::SceneManager>();
        sceneManager.CreateScene("Default Scene");
        sceneManager.SetActiveScene("Default Scene");

        PushLayer(std::make_unique<EditorLayer>());
    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp(Application::Type::EDITOR);
}