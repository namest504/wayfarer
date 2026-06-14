#include "Player.h"
#include "World.h"
#include "raymath.h"
#include <cmath>

void Player::Update(const PlayerInput& in, float dt, const World& world)
{
    yaw += in.lookYaw * dt;
    pitch = Clamp(pitch + in.lookPitch * dt, -1.4f, 1.4f);

    const float speed = in.sprint ? sprintSpeed : walkSpeed;
    const Vector3 forward{ sinf(yaw), 0.f, cosf(yaw) };
    const Vector3 right{ -cosf(yaw), 0.f, sinf(yaw) }; // right-hand perpendicular (forward x up)

    Vector3 wish = Vector3Add(Vector3Scale(forward, in.moveY), Vector3Scale(right, in.moveX));
    if (Vector3Length(wish) > 0.0001f)
    {
        wish = Vector3Normalize(wish);
    }
    velocity.x = wish.x * speed;
    velocity.z = wish.z * speed;

    velocity.y -= 30.f * dt; // gravity
    if (in.jump && grounded)
    {
        velocity.y = 11.f;
        grounded = false;
    }

    position = Vector3Add(position, Vector3Scale(velocity, dt));
    world.ResolveCollision(position, velocity, grounded, halfExtents);

    // Fell off the world → respawn at the start island.
    if (position.y < -150.f)
    {
        position = spawn;
        velocity = Vector3{ 0.f, 0.f, 0.f };
        grounded = false;
    }
}
