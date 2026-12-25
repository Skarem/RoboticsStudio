#include "RobotRenderer.hpp"

#include <cstddef>

Vector3 ToRaylib(const robotics::Vec3& v) {
    return {
        static_cast<float>(v.x),
        static_cast<float>(v.y),
        static_cast<float>(v.z)
    };
}

void DrawRobot(const robotics::Chain& chain) {
    const size_t jointCount = chain.joints.size();

    for (size_t i = 0; i < jointCount; i++) {
        Vector3 start = ToRaylib(chain.joints[i].state.world.position);
        Vector3 end;

        if (i + 1 < jointCount) {
            end = ToRaylib(chain.joints[i + 1].state.world.position);
        } else {
            end = ToRaylib(chain.endEffector.position);
        }

        // Link
        DrawCylinderEx(start, end, 0.035f, 0.028f, 24, LIGHTGRAY);

        // Joint
        DrawSphere(start, 0.058f, ORANGE);
    }

    // End effector
    DrawSphere(ToRaylib(chain.endEffector.position), 0.05f, SKYBLUE);
}
