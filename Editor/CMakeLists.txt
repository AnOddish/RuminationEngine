project(Editor LANGUAGES CXX)

add_executable(Editor)

target_sources(Editor PUBLIC 
    src/EditorApp.cpp
    src/EditorLayer.cpp
    src/Widgets/Viewport.cpp
    src/Widgets/Toolbar.cpp
    src/Widgets/Hierarchy.cpp
    src/Widgets/Inspector.cpp
    src/Widgets/AssetViewer.cpp
    src/Widgets/SystemWidget.cpp
)

target_include_directories(Editor PUBLIC ${Editor_SOURCE_DIR}/include)

target_link_libraries(Editor PUBLIC
    SDL3::SDL3
    imgui
    Engine
)

add_custom_command(TARGET Editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:Editor>
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${Editor_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:Editor>/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE_DIR:GameRuntime>/Runtime.zip" "$<TARGET_FILE_DIR:Editor>"
)

add_dependencies(Editor GameRuntime)
