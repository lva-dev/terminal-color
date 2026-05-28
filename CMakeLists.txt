cmake_minimum_required(VERSION 3.10)
project(terminal_color)

set(SRC src)
set(TARGET terminal_color)

add_library("${TARGET}" STATIC "${SRC}/terminal_color_posix.cpp")