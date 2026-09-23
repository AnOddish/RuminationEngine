#include <memory>

#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>

class GameRuntime : public RUM::Application{
public:
    GameRuntime(Application::Type type) : Application(type) {
        PushLayer(std::make_unique<RUM::GameLayer>(GetRenderer()));
    }
};

RUM::Application* RUM::CreateApplication() {
    return new GameRuntime(Application::Type::RUNTIME);
}