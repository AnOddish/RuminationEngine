project(GameCode LANGUAGES CXX)

add_library(GameCode MODULE)

target_sources(GameCode PRIVATE
    src/GameCode.cpp
)

target_include_directories(GameCode PRIVATE
    ${GameCode_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/Engine/include
)

target_compile_features(GameCode PRIVATE cxx_std_23)

target_compile_definitions(GameCode PRIVATE
    RUM_GAME_MODULE_BUILD
)

set_target_properties(GameCode PROPERTIES
    PREFIX ""
    OUTPUT_NAME "GameCode"

    RUNTIME_OUTPUT_DIRECTORY "${RUM_GAME_MODULE_OUTPUT_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${RUM_GAME_MODULE_OUTPUT_DIR}"
)

foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(GameCode PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${config} "${RUM_GAME_MODULE_OUTPUT_DIR}"
        LIBRARY_OUTPUT_DIRECTORY_${config} "${RUM_GAME_MODULE_OUTPUT_DIR}"
    )
endforeach()