cmake_minimum_required(VERSION 3.21)
project(RoboticsStudio LANGUAGES C CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
add_subdirectory(external/RoboticsCore)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(external/raylib)

# Sandbox
add_executable(sandbox applications/sandbox/main.cpp)

# Visualizer
add_executable(visualizer
    applications/visualizer/main.cpp
    applications/visualizer/RobotRenderer.cpp
)

target_compile_features(sandbox PRIVATE cxx_std_20)
target_compile_options(sandbox PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_link_libraries(sandbox PRIVATE RoboticsCore::robotics)

target_compile_features(visualizer PRIVATE cxx_std_20)
target_compile_options(visualizer PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_link_libraries(visualizer PRIVATE
    RoboticsCore::robotics
    raylib
)