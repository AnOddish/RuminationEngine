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

add_dependencies(GameRuntime GameCode)

add_custom_command(TARGET GameRuntime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:GameRuntime>"
        "${CMAKE_SOURCE_DIR}/TestApp"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_RUNTIME_DLLS:GameRuntime>"
        "${CMAKE_SOURCE_DIR}/TestApp"
    COMMAND_EXPAND_LISTS
    COMMENT "Copying GameRuntime and its runtime dependencies to TestApp"
)
