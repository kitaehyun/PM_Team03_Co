cmake_minimum_required(VERSION 3.16)

project(Team03)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

add_executable(main ${SOURCES})

target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(main
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

target_compile_options(main PRIVATE
    -Wall
    -Wextra
)

set_target_properties(main PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)