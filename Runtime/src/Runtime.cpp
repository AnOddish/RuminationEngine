#include <memory>

#include <EntryPoint.h>

#include <LayerStack/GameLayer.h>
#include <Core/ServiceLocator.h>
#include <Core/GameModule.h>

class GameRuntime : public RUM::Application{
public:
    GameRuntime(Application::Type type) : Application(type) {
        PushLayer(std::make_unique<RUM::GameLayer>(GetScene()));
        auto& projects = RUM::ServiceLocator::Get<RUM::ProjectManager>();
        projects.OpenProject(std::filesystem::current_path());

        auto modulePath = projects.GetGameModulePath();
        if(!modulePath.empty()) {
            mGameModule.Load(modulePath);
        }
    }

private:
    RUM::GameModule mGameModule;
};

RUM::Application* RUM::CreateApplication() {
    return new GameRuntime(Application::Type::RUNTIME);
}