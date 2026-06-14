// First/third-person explorer. Pure simulation (no rendering) so it runs headless.
#pragma once
#include "raylib.h"

struct PlayerInput
{
    float moveX = 0.f;     // strafe: +right
    float moveY = 0.f;     // forward: +forward
    float lookYaw = 0.f;   // delta this frame
    float lookPitch = 0.f; // delta this frame
    bool sprint = false;
    bool jump = false;
};

class Player
{
public:
    Vector3 position{ 0.f, 2.f, 0.f };
    Vector3 velocity{ 0.f, 0.f, 0.f };
    float yaw = 0.f;        // radians, facing
    float pitch = -0.15f;   // radians
    float walkSpeed = 12.f;
    float sprintSpeed = 22.f;
    bool grounded = true;

    void Update(const PlayerInput& in, float dt);
};
