cmake_minimum_required(VERSION 3.21)
project(RoboticsStudio LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
add_subdirectory(external/RoboticsCore)

# Sandbox
add_executable(sandbox applications/sandbox/main.cpp)

target_compile_features(sandbox PRIVATE cxx_std_20)
target_compile_options(sandbox PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_link_libraries(sandbox PRIVATE RoboticsCore::robotics)