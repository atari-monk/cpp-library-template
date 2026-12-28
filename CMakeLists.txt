cmake_minimum_required(VERSION 3.20)

project(my_library
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(my_library STATIC
    src/example/example.cpp
)

add_library(my_library::my_library ALIAS my_library)

target_include_directories(my_library
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

add_executable(hello_world
    examples/hello_world.cpp
)

target_link_libraries(hello_world
    PRIVATE my_library::my_library
)

set_target_properties(hello_world PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples"
)

enable_testing()

add_executable(test_main
    tests/test_main.cpp
)

target_link_libraries(test_main
    PRIVATE my_library::my_library
)

add_test(
    NAME my_library_tests
    COMMAND test_main
)
