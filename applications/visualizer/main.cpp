#include <raylib.h>

#include "RobotRenderer.hpp"

#include <robotics/IKSolver.hpp>
#include <robotics/Kinematics.hpp>

#include <cmath>

robotics::Chain InitRobot() {
    robotics::Chain chain;
    chain.base.position = {0.0, 0.65, 0.0};
    chain.joints = {
        {
            .config {
                .axis           = robotics::UnitY,
                .linkTransform  = {.position = {0.25, 0.0, 0.0}},
                .minAngle       = -120 * DEG2RAD,
                .maxAngle       =  120 * DEG2RAD,
                .initialAngle   =  0   * DEG2RAD,
                .postureWeightScale = 0.3
            },
            .state {}
        },
        {
            .config {
                .axis           = robotics::UnitZ,
                .linkTransform  = {.position = {0.50, 0.0, 0.0}},
                .minAngle       = -85 * DEG2RAD,
                .maxAngle       =  75 * DEG2RAD,
                .initialAngle   =  20  * DEG2RAD,
                .postureWeightScale = 1.0
            },
            .state {}
        },
        {
            .config {
                .axis           = robotics::UnitZ,
                .linkTransform  = {.position = {0.75, 0.0, 0.0}},
                .minAngle       = -150 * DEG2RAD,
                .maxAngle       = -15 * DEG2RAD,
                .initialAngle   =  -95 * DEG2RAD,
                .postureWeightScale = 1.5
            },
            .state {}
        }
    };

    for (robotics::Joint& joint : chain.joints) {
        joint.state.angle = joint.config.initialAngle;
    }

    return chain;
}

robotics::Vec3 StepTarget(double t) {
    // Sweep across the ground, then lift the foot on the return stroke.
    const double phase = 1.6 * t;
    const double lift = std::fmax(0.0, std::sin(phase));
    return {0.88 + 0.12 * lift, 0.06 + 0.32 * lift * lift, 0.55 * std::cos(phase)};
}
int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "RoboticsStudio");

    Camera3D camera{};
    camera.position = { 1.65f, 1.55f, 2.85f };
    camera.target   = { 0.45f, 0.48f, 0.0f };
    camera.up       = { 0.0f, 1.0f, 0.0f };
    camera.fovy     = 34.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    SetTargetFPS(60);

    robotics::Chain robot = InitRobot();

    robotics::IKConfig ikConfig = {
        .alpha = 0.5,
        .tolerance = 0.001,
        .maxIterations = 120
    };

    robotics::IKSolver solver(robot.joints.size(), ikConfig);

    while (!WindowShouldClose()) {

        const auto target = StepTarget(GetTime());
        robotics::IKResult result = solver.Solve(robot, target);

        BeginDrawing();

        ClearBackground({ 17, 24, 38, 255 });

        BeginMode3D(camera);

        DrawGrid(14, 0.25f);
        for (int i = 0; i < 96; ++i) {
            const double dt = 2.0 * PI / (96 * 1.6);
            DrawLine3D(ToRaylib(StepTarget(i * dt)), ToRaylib(StepTarget((i + 1) * dt)),
                       Color{65, 154, 173, 255});
        }
        DrawRobot(robot);
        DrawSphereWires(ToRaylib(target), 0.078f, 6, 8, result.converged ? SKYBLUE : RED);

        EndMode3D();

        DrawText("LEG IK", 28, 24, 24, RAYWHITE);
        DrawText(TextFormat("Tracking error  %.2f mm", result.finalError * 1000.0),
                 28, 58, 18, result.converged ? SKYBLUE : ORANGE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
