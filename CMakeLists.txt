cmake_minimum_required(VERSION 3.28)

include(FetchContent)

FetchContext_Declare(
    SDL3
    GIT_REPOSITORY "https://github.com/libsdl-org/SDL.git"
    GIT_TAG release-3.4.16
)

include(imgui.cmake)

add_subdirectory(Engine)
add_subdirectory(Editor)
add_subdirectory(Runtime)