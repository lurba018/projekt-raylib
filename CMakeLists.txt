cmake_minimum_required(VERSION 3.16)
project(material_sandbox C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -O2)
endif()

set(RAYLIB_DIR "${CMAKE_SOURCE_DIR}/third_party/raylib")
set(RAYLIB_LIB "${RAYLIB_DIR}/src/libraylib.a")

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")

add_executable(sandbox ${PROJECT_SOURCES})

target_include_directories(sandbox PRIVATE
    "${CMAKE_SOURCE_DIR}/include"
    "${RAYLIB_DIR}/src"
)

target_link_libraries(sandbox PRIVATE
    "${RAYLIB_LIB}"
    GL
    m
    pthread
    dl
    rt
    X11
)

set_target_properties(sandbox PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)