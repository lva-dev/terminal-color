cmake_minimum_required(VERSION 3.10)
project(terminal_color)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(TARGET "terminal_color")
set(SOURCE "${PROJECT_SOURCE_DIR}/src")
set(INCLUDE "${PROJECT_SOURCE_DIR}/include")

add_library("${TARGET}" STATIC)
target_include_directories("${TARGET}" PUBLIC "${INCLUDE}")

if (UNIX)
    target_sources("${TARGET}" PUBLIC "${SOURCE}/terminal_color_posix.cpp")
    target_link_libraries("${TARGET}" PUBLIC "ncurses")
else()
    message(FATAL_ERROR
        "This platform is not supported.\n
        Supported platforms for `terminal_color` include:\n
            - Linux")
endif()

add_subdirectory(examples)