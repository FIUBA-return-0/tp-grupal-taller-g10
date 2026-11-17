cmake_minimum_required(VERSION 3.24)
project(taller_editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EDITOR_BACKEND_SOURCES
        catalog.cpp
        scenario.cpp
        editor_controller.cpp
        world_exporter.cpp
)

add_executable(taller_editor main.cpp ${EDITOR_BACKEND_SOURCES})

target_include_directories(taller_editor PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
find_package(nlohmann_json 3.2.0 CONFIG REQUIRED)
target_link_libraries(taller_editor PRIVATE nlohmann_json::nlohmann_json)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_sources(taller_editor PRIVATE editor_window.cpp)
target_link_libraries(taller_editor PRIVATE Qt6::Widgets)

include(CTest)
if(BUILD_TESTING)
    add_executable(editor_backend_tests tests/backend_tests.cpp ${EDITOR_BACKEND_SOURCES})
    target_include_directories(editor_backend_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(editor_backend_tests PRIVATE nlohmann_json::nlohmann_json)
    add_test(NAME editor_backend_tests COMMAND editor_backend_tests)
endif()
