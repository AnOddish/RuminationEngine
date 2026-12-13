project(Engine LANGUAGES CXX)

add_library(Engine STATIC)

target_precompile_headers(Engine PUBLIC ${Engine_SOURCE_DIR}/include/pch.h)

target_sources(Engine PRIVATE
    src/Core/Application.cpp
    src/Core/Window.cpp
    src/Core/Renderer.cpp
    src/Core/ImGuiContext.cpp
    src/Core/ProjectManager.cpp
    src/Core/AssetManager.cpp

    src/LayerStack/LayerStack.cpp
    src/LayerStack/GameLayer.cpp
    
    src/SceneManagement/Scene.cpp
    src/SceneManagement/ECS/Registry.cpp
    src/SceneManagement/Systems/RendererSystem.cpp
    src/Lua/LuaContext.cpp
    src/Lua/LuaSystem.cpp
    src/Lua/LuaComponentRef.cpp

    src/Physics/PhysicsService.cpp
    src/Physics/PhysicsSystem.cpp
    src/Core/InputManager.cpp
    src/SceneManagement/SceneManager.cpp
)

target_include_directories(Engine
PUBLIC
    ${Engine_SOURCE_DIR}/include
PRIVATE
    ${Engine_SOURCE_DIR}/external
)

target_compile_features(Engine PUBLIC cxx_std_23)

target_link_libraries(Engine
 PUBLIC
    SDL3::SDL3
    imgui
    box2d
    EnTT::EnTT
    glm::glm
    lua_static
    sol2::sol2
    miniz
PRIVATE
    nlohmann_json::nlohmann_json
)