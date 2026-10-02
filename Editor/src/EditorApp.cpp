#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>
#include <Core/ServiceLocator.h>

#include "EditorLayer.h"

class EditorApp : public RUM::Application {
public:
    EditorApp(Application::Type type) : Application(type){
        PushLayer(std::make_unique<RUM::GameLayer>());
        PushLayer(std::make_unique<EditorLayer>(RUM::ServiceLocator::Get<RUM::Scene>()));
    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp(Application::Type::EDITOR);
}