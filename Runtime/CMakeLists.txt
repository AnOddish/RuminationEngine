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

add_custom_command(TARGET GameRuntime POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:GameRuntime>
    COMMAND ${CMAKE_COMMAND} -E tar cf "Runtime.zip" --format=zip $<TARGET_FILE_NAME:SDL3::SDL3> $<TARGET_FILE_NAME:GameRuntime>
    COMMENT "Creating Runtime.zip with SDL3.dll and GameRuntime.exe"
)