#include "Player.h"
#include "World.h"
#include "raymath.h"
#include <cmath>

void Player::Update(const PlayerInput& in, float dt, const World& world)
{
    const float gravity = 30.f;
    const float jumpVel = 11.f;
    const float glideFall = 3.5f;   // capped descent speed while gliding
    const float drainRate = 22.f;   // stamina/sec while sprinting or gliding
    const float regenRate = 18.f;   // stamina/sec recovery
    const float regenDelay = 0.7f;  // delay before regen kicks in

    yaw += in.lookYaw * dt;
    pitch = Clamp(pitch + in.lookPitch * dt, -1.4f, 1.4f);

    const bool moving = (fabsf(in.moveX) + fabsf(in.moveY)) > 0.01f;
    sprinting = in.sprint && moving && grounded && stamina > 0.f;
    const float speed = sprinting ? sprintSpeed : walkSpeed;

    const Vector3 forward{ sinf(yaw), 0.f, cosf(yaw) };
    const Vector3 right{ -cosf(yaw), 0.f, sinf(yaw) };
    Vector3 wish = Vector3Add(Vector3Scale(forward, in.moveY), Vector3Scale(right, in.moveX));
    if (Vector3Length(wish) > 0.0001f)
    {
        wish = Vector3Normalize(wish);
    }
    velocity.x = wish.x * speed;
    velocity.z = wish.z * speed;

    velocity.y -= gravity * dt;
    if (in.jump && grounded)
    {
        velocity.y = jumpVel;
        grounded = false;
    }

    // Glide: hold while airborne and descending; caps fall speed, costs stamina.
    gliding = in.glide && !grounded && velocity.y < 0.f && stamina > 0.f;
    if (gliding && velocity.y < -glideFall)
    {
        velocity.y = -glideFall;
    }

    // Stamina drain / regen.
    if (sprinting || gliding)
    {
        stamina = fmaxf(0.f, stamina - drainRate * dt);
        regenTimer = regenDelay;
    }
    else if (regenTimer > 0.f)
    {
        regenTimer -= dt;
    }
    else
    {
        stamina = fminf(maxStamina, stamina + regenRate * dt);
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
