#include <iostream>
#include <numbers>

#include "robotics/IKSolver.hpp"

using namespace robotics;

constexpr double DEG2RAD = std::numbers::pi / 180.0;

int main()
{
    // Initialization
    Chain chain;
    chain.base.position = {0.5, 0.6, 0.0};
    chain.joints = {
        {
            .config {
                .axis = UnitY,
                .linkTransform = {.position = {0.25, 0.0, 0.0}},
                .minAngle = -60*DEG2RAD,
                .maxAngle = 60*DEG2RAD,
                .initialAngle = 0*DEG2RAD,
                .postureWeightScale = 0.3
            },
            .state {}
        },
        {
            .config {
                .axis = UnitZ,
                .linkTransform = {.position = {0.50, 0.0, 0.0}},
                .minAngle = -90*DEG2RAD,
                .maxAngle = 60*DEG2RAD,
                .initialAngle = 20*DEG2RAD,
                .postureWeightScale = 1.0
            }, 
            .state {}
        },
        {
            .config {
                .axis = UnitZ,
                .linkTransform = {.position = {0.75, 0.0, 0.0}},
                .minAngle = -160*DEG2RAD,
                .maxAngle = 60*DEG2RAD,
                .initialAngle = -70*DEG2RAD,
                .postureWeightScale = 1.5
            }, 
            .state {}
        }
    };

    for (Joint& joint : chain.joints)
        joint.state.angle = joint.config.initialAngle;

    IKConfig ikConfig = {
        .alpha = 1.0,
        .tolerance = 0.01,
        .maxIterations = 1000
    };
    
    IKSolver solver(chain.joints.size(), ikConfig);

    Vec3 target { 1.5, 0.5, 0.2 };

    IKResult result = solver.Solve(chain, target);

    std::cout << "Converged : " << result.converged << "\n";
    std::cout << "Iterations : " << result.iterations << "\n";
    std::cout << "Error : " << result.finalError << "\n";

    return 0;
}
