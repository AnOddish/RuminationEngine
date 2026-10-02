#include "Core/GameModuleAPI.h"

#include <new>

namespace {

template<class Derived>
struct SystemCRTP {
    void update(float dt) {
        static_cast<Derived*>(this)->onUpdate(dt);
    }
};

class ExampleSystem : public SystemCRTP<ExampleSystem> {
public:
    explicit ExampleSystem(const RUM::Module::EngineAPI* engine)
        : engine_(engine) {}

    void onUpdate(float dt) {
        elapsed_ += dt;
        if (elapsed_ >= 1.0f) {
            elapsed_ = 0.0f;
            if (engine_->log) {
                engine_->log(engine_->context, "ExampleSystem tick");
            }
        }
    }

private:
    const RUM::Module::EngineAPI* engine_;
    float elapsed_ = 0.0f;
};

void* create(const RUM::Module::EngineAPI* engine) {
    if (!engine || !engine->log) {
        return nullptr;
    }
    return new (std::nothrow) ExampleSystem(engine);
}

void update(void* instance, float dt) {
    if (instance) {
        static_cast<ExampleSystem*>(instance)->update(dt);
    }
}

void destroy(void* instance) {
    delete static_cast<ExampleSystem*>(instance);
}

const RUM::Module::GameModuleAPI api{
    GAME_MODULE_API_VERSION,
    1,
    sizeof(RUM::Module::GameModuleAPI),
    &create,
    &update,
    &destroy
};

} // namespace

extern "C" const RUM::Module::GameModuleAPI* RumGetGameModuleApi() {
    return &api;
}