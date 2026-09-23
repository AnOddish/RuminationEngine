project(Engine LANGUAGES CXX)

add_library(Engine STATIC)

target_precompile_headers(Engine PRIVATE ${Engine_SOURCE_DIR}/include/pch.h)

target_sources(Engine PRIVATE
    src/Core/Application.cpp
)

target_include_directories(Engine PUBLIC ${Engine_SOURCE_DIR}/include)

target_link_libraries(Engine PUBLIC
    SDL3::SDL3
    imgui
)