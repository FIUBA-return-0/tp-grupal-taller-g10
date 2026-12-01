cmake_minimum_required(VERSION 3.24)
project(tp_final LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS ON)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif ()

option(WARNINGS_AS_ERRORS "Warnings como errores" ON)
option(WITH_SDL "Compilar con soporte para SDL (cliente gráfico)" ON)
set(STARDEW_DATA_ROOT "" CACHE PATH "Carpeta de datos instalados (vacio: relativo al directorio actual)")
set(STARDEW_CONFIG_ROOT "" CACHE PATH "Carpeta de configuracion instalada (vacio: relativo al directorio actual)")

# rutas que usa common/paths.h en cada programa cuando se compila para instalar
function(stardew_install_paths target program)
    if (STARDEW_DATA_ROOT)
        target_compile_definitions(${target} PRIVATE
                STARDEW_DATA_DIR="${STARDEW_DATA_ROOT}/${program}/"
                STARDEW_CONFIG_DIR="${STARDEW_CONFIG_ROOT}/")
    endif ()
endfunction()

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

# cosas del pre-commit
find_program(PRE_COMMIT_EXECUTABLE pre-commit)
if (EXISTS "${CMAKE_SOURCE_DIR}/.git")
    if (PRE_COMMIT_EXECUTABLE)
        execute_process(
                COMMAND ${PRE_COMMIT_EXECUTABLE} install
                WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
                RESULT_VARIABLE PRE_COMMIT_RESULT
        )
        if (NOT PRE_COMMIT_RESULT EQUAL 0)
            message(WARNING "No se pudo instalar el pre-commit")
        endif ()
    else ()
        message(WARNING "pre-commit NO esta instalado (pip install pre-commit): los commits no se van a chequear")
    endif ()
endif ()

# glob_recurse se meete a carpetas y busca lo que cumpla con cierto nombre
# configure_depends hace que cada vez que buildee se haga esta busqueda
# todo esto se guarda en common_files,server_files y client_files
file(GLOB_RECURSE COMMON_FILES CONFIGURE_DEPENDS common/*.cpp common/*.h)
file(GLOB_RECURSE SERVER_FILES CONFIGURE_DEPENDS server/*.cpp server/*.h)
file(GLOB_RECURSE CLIENT_FILES CONFIGURE_DEPENDS client/*.cpp client/*.h)


# crea una libreria esttatica con los archivos de common
# es PUBLIC pq todos lo van a usar ( server y common )
add_library(tp_common STATIC ${COMMON_FILES})
target_include_directories(tp_common PUBLIC ${CMAKE_SOURCE_DIR})
target_compile_options(tp_common PRIVATE ${WARNINGS})
find_package(tomlplusplus CONFIG REQUIRED)
find_package(nlohmann_json 3.2.0 QUIET)
if (NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(json
            URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
    FetchContent_MakeAvailable(json)
endif ()
target_link_libraries(tp_common PUBLIC tomlplusplus::tomlplusplus)

#agrega ejecutable para el servidor, le da las librerias que tiene que usar y las opcioens de compilacion
add_executable(server ${SERVER_FILES})
target_link_libraries(server PRIVATE tp_common)
target_link_libraries(server PRIVATE nlohmann_json::nlohmann_json)
target_compile_options(server PRIVATE ${WARNINGS})
stardew_install_paths(server server)

add_custom_command(TARGET server POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/server/maps/available"
        "$<TARGET_FILE_DIR:server>/maps/available"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/server/persistence.toml
        ${CMAKE_SOURCE_DIR}/server/config.toml
        ${CMAKE_SOURCE_DIR}/server/maps/available/world_1.json
        ${CMAKE_SOURCE_DIR}/server/maps/available/world_2.json
        ${CMAKE_SOURCE_DIR}/server/maps/available/world_3.json
        ${CMAKE_SOURCE_DIR}/server/maps/available/world_4.json
        ${CMAKE_SOURCE_DIR}/server/maps/fixed/house_interior.json
        ${CMAKE_SOURCE_DIR}/server/maps/fixed/house_pierre.json
        ${CMAKE_SOURCE_DIR}/server/maps/fixed/house_marnie.json
        ${CMAKE_SOURCE_DIR}/server/maps/fixed/house_clint.json
        ${CMAKE_SOURCE_DIR}/server/maps/fixed/house_robin.json
        $<TARGET_FILE_DIR:server>

)

if (WITH_SDL)
    find_package(SDL2pp REQUIRED)
    add_executable(client ${CLIENT_FILES}
            client/render/sprite_maps/objects_map.h
            client/ui/world/layers/minerals_layer.cpp
            client/ui/world/layers/minerals_layer.h
            client/ui/hud/shop_sell_row.cpp
            client/ui/hud/shop_sell_row.h
            client/ui/controllers/chest_controller.cpp
            client/ui/controllers/chest_controller.h
            client/ui/hud/chest_view.cpp
            client/ui/hud/chest_view.h
            client/ui/components/map_selector.cpp
            client/ui/components/map_selector.h
            client/render/frame_animator.cpp
            client/render/frame_animator.h
            client/ui/world/entities/entity_view.cpp
            client/ui/world/entities/entity_view.h
            client/ui/world/world_sounds.cpp
            client/ui/world/world_sounds.h
            client/resources/audio/music_id.h
            client/resources/audio/music_catalog.h
            client/state/events/combat_events.h)
    target_link_libraries(client PRIVATE tp_common SDL2pp::SDL2pp)
    target_compile_options(client PRIVATE ${WARNINGS})
    stardew_install_paths(client client)

    # copia los assets al lado del binario despues de cada build
    add_custom_command(TARGET client POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/client/assets
            $<TARGET_FILE_DIR:client>/assets)
else ()
    message(STATUS "Saltando la compilación del cliente (SDL desactivado)")
endif ()

include(CTest)
if (BUILD_TESTING)
    find_package(GTest CONFIG QUIET)
    if (NOT TARGET GTest::gtest_main)
        include(FetchContent)
        FetchContent_Declare(googletest
                URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
                DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
        FetchContent_MakeAvailable(googletest)
    endif ()

    add_executable(taller_tests tests/protocol_test.cpp)
    target_link_libraries(taller_tests PRIVATE tp_common GTest::gtest_main)
    target_compile_options(taller_tests PRIVATE ${WARNINGS})

    include(GoogleTest)
    gtest_discover_tests(taller_tests PROPERTIES TIMEOUT 10 RESOURCE_LOCK protocol_port)
endif ()
