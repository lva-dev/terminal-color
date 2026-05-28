set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/examples")

link_libraries(terminal_color)

add_executable(basic basic.cpp)