#include <EntryPoint.h>

#include <iostream>

class EditorApp : public RUM::Application {
public:
    EditorApp(Application::Type type) : Application(type){

    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp(Application::Type::EDITOR);
}