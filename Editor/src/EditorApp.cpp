#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>

#include "EditorLayer.h"

class EditorApp : public RUM::Application {
public:
    EditorApp(Application::Type type) : Application(type){
        PushLayer(std::make_unique<RUM::GameLayer>(GetRenderer(), GetScene()));
        PushLayer(std::make_unique<EditorLayer>(GetRenderer(), GetProjectManager(), GetScene()));
    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp(Application::Type::EDITOR);
}