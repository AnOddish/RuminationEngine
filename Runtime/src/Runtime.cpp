#include <memory>

#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>

#include <Core/ServiceLocator.h>
#include <Core/Window.h>

class GameRuntime : public RUM::Application{
public:
    GameRuntime(Application::Type type) : Application(type) {
        PushLayer(std::make_unique<RUM::GameLayer>());
        RUM::ServiceLocator::Get<RUM::ProjectManager>().OpenProject(std::filesystem::current_path());
        const std::string name = RUM::ServiceLocator::Get<RUM::ProjectManager>().GetProjectName();
        RUM::ServiceLocator::Get<RUM::Window>().RenameWindow(name);
    }
};

RUM::Application* RUM::CreateApplication() {
    return new GameRuntime(Application::Type::RUNTIME);
}