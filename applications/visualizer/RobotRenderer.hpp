#pragma once

#include <raylib.h>

#include <robotics/Chain.hpp>

Vector3 ToRaylib(const robotics::Vec3& v);

void DrawRobot(const robotics::Chain& chain);