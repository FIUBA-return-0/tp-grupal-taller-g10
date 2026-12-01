cmake_minimum_required(VERSION 3.24)
project(taller_editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

option(WARNINGS_AS_ERRORS "Warnings como errores" ON)

# mismos warnings que el proyecto principal
set(WARNINGS
        -Wall
        -Wextra
        -Wmisleading-indentation
        -Wzero-as-null-pointer-constant
        -Wnon-virtual-dtor
        -Wunused
        -Woverloaded-virtual
        -Wpedantic
        -Wnull-dereference
        -Wformat=2
        -Wno-format-nonliteral
        -Wimplicit-fallthrough
)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    list(APPEND WARNINGS
            -Wduplicated-cond
            -Wduplicated-branches
            -Wlogical-op
            -Wsuggest-override
    )
endif ()

if (WARNINGS_AS_ERRORS)
    list(APPEND WARNINGS -Werror)
endif ()

set(EDITOR_BACKEND_SOURCES
        ../common/world/catalog.cpp
        scenario.cpp
        editor_controller.cpp
        world_exporter.cpp
        world_validator.cpp
        world_importer.cpp
)

add_executable(taller_editor main.cpp ${EDITOR_BACKEND_SOURCES})

target_include_directories(taller_editor PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
find_package(nlohmann_json 3.2.0 CONFIG QUIET)
if (NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(json
            URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
    FetchContent_MakeAvailable(json)
endif ()
target_link_libraries(taller_editor PRIVATE nlohmann_json::nlohmann_json)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_sources(taller_editor PRIVATE editor_window.cpp sprite_cache.cpp terrain_canvas.cpp editor_window.ui)
target_link_libraries(taller_editor PRIVATE Qt6::Widgets)
target_compile_options(taller_editor PRIVATE ${WARNINGS})

set(STARDEW_DATA_ROOT "" CACHE PATH "Carpeta de datos instalados (vacio: relativo al directorio actual)")
if (STARDEW_DATA_ROOT)
    target_compile_definitions(taller_editor PRIVATE EDITOR_ASSETS_DIR="${STARDEW_DATA_ROOT}/editor/assets/")
endif ()

include(CTest)
if (BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/backend_tests.cpp")
    add_executable(editor_backend_tests tests/backend_tests.cpp ${EDITOR_BACKEND_SOURCES})
    target_include_directories(editor_backend_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(editor_backend_tests PRIVATE nlohmann_json::nlohmann_json)
    target_compile_options(editor_backend_tests PRIVATE ${WARNINGS})
    add_test(NAME editor_backend_tests COMMAND editor_backend_tests)
endif ()
