#pragma once

#include <cstdint>

namespace RUM::Module {
    #define GAME_MODULE_API_VERSION 1

    struct EngineAPI {
        std::uint32_t version;
        std::uint32_t structSize;
        void* context;
        void (*log)(void* context, const char* message);
    };

    struct GameModuleAPI  {
        std::uint32_t version;
        std::uint32_t structVersion;
        std::uint32_t structSize;
        void* (*create)(const EngineAPI* engine);
        void (*update)(void* instance, float dt);
        void (*destroy)(void* instance);
    };
}

#if defined(RUM_GAME_MODULE_BUILD) && defined(_WIN32)
    #define RUM_GAME_MODULE_EXPORT __declspec(dllexport)
#elif defined(RUM_GAME_MODULE_BUILD) && (defined(__GNUC__) || defined(__clang__))
    #define RUM_GAME_MODULE_EXPORT __attribute__((visibility("default")))
#else
    #define RUM_GAME_MODULE_EXPORT
#endif

extern "C" RUM_GAME_MODULE_EXPORT
const RUM::Module::GameModuleAPI* RumGetGameModuleApi();