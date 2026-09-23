project(Runtime LANGUAGES CXX)

add_executable(GameRuntime)

target_sources(GameRuntime PUBLIC 
    src/Runtime.cpp
)

target_include_directories(GameRuntime PUBLIC ${GameRuntime_SOURCE_DIR}/include)

target_link_libraries(GameRuntime PUBLIC
    SDL3::SDL3
    imgui
    Engine
)