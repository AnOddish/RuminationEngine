#include <EntryPoint.h>

#include <iostream>

#include "EditorLayer.h"

class EditorApp : public RUM::Application {
public:
    EditorApp(Application::Type type) : Application(type){
        PushLayer(std::make_unique<EditorLayer>(GetRenderer()));
    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp(Application::Type::EDITOR);
}