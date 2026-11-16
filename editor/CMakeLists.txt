cmake_minimum_required(VERSION 3.24)
project(taller_editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(taller_editor
        main.cpp
        catalog.cpp
        scenario.cpp
        editor_controller.cpp
        world_exporter.cpp
)

target_include_directories(taller_editor PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")
find_package(nlohmann_json 3.2.0 CONFIG REQUIRED)
target_link_libraries(taller_editor PRIVATE nlohmann_json::nlohmann_json)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
target_sources(taller_editor PRIVATE editor_window.cpp)
target_link_libraries(taller_editor PRIVATE Qt6::Widgets)
