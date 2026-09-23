project(Editor LANGUAGES CXX)

add_executable(Editor)

target_sources(Editor PUBLIC 
    src/EditorApp.cpp
)

target_include_directories(Editor PUBLIC ${Editor_SOURCE_DIR}/include)

target_link_libraries(Editor PUBLIC
    SDL3::SDL3
    imgui
    Engine
)

target_compile_definitions(Editor PUBLIC EDITOR)