cmake_minimum_required(VERSION 3.28)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    glm 
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
)
FetchContent_Declare(
    EnTT
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG        v3.16.0
)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
    GIT_TAG release-3.4.16
)
FetchContent_Declare(
    json
    GIT_REPOSITORY "https://github.com/nlohmann/json.git"
    GIT_TAG v3.12.0
)
FetchContent_Declare(
    sol2
    GIT_REPOSITORY "https://github.com/ThePhD/sol2.git"
    GIT_TAG c1f95a7
)
FetchContent_Declare(
    LuaStatic
    GIT_REPOSITORY "https://github.com/walterschell/Lua"
    GIT_TAG v5.4.7
)
FetchContent_Declare(
    box2d
    GIT_REPOSITORY "https://github.com/erincatto/box2d.git"
    GIT_TAG v3.1.1
)
FetchContent_MakeAvailable(SDL3 json Entt glm sol2 LuaStatic box2d)

include(imgui.cmake)

add_subdirectory(Engine)
add_subdirectory(Editor)
add_subdirectory(Runtime)

if (WIN32)
   add_custom_target(StageRuntime
       COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:GameRuntime>
       COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Editor>
   )
   add_dependencies(GameRuntime StageRuntime)
   add_dependencies(Editor StageRuntime)
endif()