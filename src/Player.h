// First/third-person explorer. Pure simulation (no rendering) so it runs headless.
#pragma once
#include "raylib.h"

class World;

struct PlayerInput
{
    float moveX = 0.f;     // strafe: +right
    float moveY = 0.f;     // forward: +forward
    float lookYaw = 0.f;   // delta this frame
    float lookPitch = 0.f; // delta this frame
    bool sprint = false;
    bool jump = false;     // edge (tap) → jump when grounded / off wall
    bool glide = false;    // held while airborne → glide
    bool climb = false;    // held while against a wall → climb
};

class Player
{
public:
    Vector3 position{ 0.f, 10.f, 0.f };   // collider center
    Vector3 velocity{ 0.f, 0.f, 0.f };
    Vector3 halfExtents{ 0.5f, 1.0f, 0.5f };
    Vector3 spawn{ 0.f, 10.f, 0.f };
    float yaw = 0.f;        // radians, facing
    float pitch = -0.15f;   // radians, look up/down
    float walkSpeed = 12.f;
    float sprintSpeed = 22.f;
    float maxStamina = 100.f;
    float stamina = 100.f;
    bool grounded = false;
    bool gliding = false;   // for HUD/feedback
    bool sprinting = false; // for HUD/feedback
    bool climbing = false;  // for HUD/feedback

    // Integrates input + gravity + glide, manages stamina, then resolves collision.
    void Update(const PlayerInput& in, float dt, const World& world);

private:
    float regenTimer = 0.f;
    bool glideLatched = false; // true after gliding to exhaustion → blocks auto-resume until key release/land
};
