cmake_minimum_required(VERSION 3.21)
project(RobotIK LANGUAGES CXX)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(robotics STATIC
    robotics/math/Vec3.cpp
    robotics/math/Mat3.cpp
    robotics/math/Transform.cpp
    robotics/math/Mat.cpp

    robotics/Kinematics.cpp
    robotics/IKSolver.cpp
)
target_include_directories(robotics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(robotics PUBLIC cxx_std_17)
target_compile_options(robotics PRIVATE -Wall -Wextra -Werror -Wpedantic)
target_compile_definitions(robotics PUBLIC ROBOTICS_ENABLE_PRINT)

add_executable(sandbox applications/sandbox/main.cpp)
target_compile_features(sandbox PRIVATE cxx_std_20)
target_link_libraries(sandbox PRIVATE robotics)
