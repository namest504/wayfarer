#include "Player.h"
#include "raymath.h"
#include <cmath>

void Player::Update(const PlayerInput& in, float dt)
{
    yaw += in.lookYaw * dt;
    pitch += in.lookPitch * dt;
    pitch = Clamp(pitch, -1.4f, 1.4f);

    const float speed = in.sprint ? sprintSpeed : walkSpeed;
    const Vector3 forward{ sinf(yaw), 0.f, cosf(yaw) };
    const Vector3 right{ cosf(yaw), 0.f, -sinf(yaw) };

    Vector3 wish = Vector3Add(Vector3Scale(forward, in.moveY), Vector3Scale(right, in.moveX));
    if (Vector3Length(wish) > 0.0001f)
    {
        wish = Vector3Normalize(wish);
    }
    velocity.x = wish.x * speed;
    velocity.z = wish.z * speed;

    // Gravity + placeholder ground plane at y=2 (island collision comes later).
    velocity.y -= 30.f * dt;
    if (in.jump && grounded)
    {
        velocity.y = 10.f;
        grounded = false;
    }

    position = Vector3Add(position, Vector3Scale(velocity, dt));
    if (position.y <= 2.f)
    {
        position.y = 2.f;
        velocity.y = 0.f;
        grounded = true;
    }
}
