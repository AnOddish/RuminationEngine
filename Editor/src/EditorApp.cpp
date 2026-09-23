#include <EntryPoint.h>

#include <iostream>

class EditorApp : public RUM::Application {
public:
    EditorApp() {
        std::cout << "Hello from Editor Class" << std::endl;
    }
};

RUM::Application* RUM::CreateApplication() {
    return new EditorApp();
}