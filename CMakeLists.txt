cmake_minimum_required(VERSION 3.10)
project(NewCpp LANGUAGES CXX)

# Set C++ standard globally
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output path
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include header files
include_directories(${PROJECT_SOURCE_DIR}/include)

# Main executable
add_executable(tpool src/tpool.cpp)
# target_link_libraries(main PRIVATE mylib)

# Optional: add library
# add_library(mylib src/adder.cpp)


# Optional: enable testing
enable_testing()
# add_executable(test_app tests/test_main.cpp)
# add_test(NAME ExampleTest COMMAND test_app)
# target_link_libraries(test_app PRIVATE mylib)
