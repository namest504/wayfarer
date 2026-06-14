#include "Player.h"
#include "World.h"
#include "raymath.h"
#include <cmath>

void Player::Update(const PlayerInput& in, float dt, const World& world)
{
    const float gravity = 30.f;
    const float jumpVel = 11.f;
    const float glideFall = 3.5f;
    const float climbSpeed = 6.f;
    const float drainRate = 22.f;
    const float regenRate = 18.f;
    const float regenDelay = 0.7f;

    yaw += in.lookYaw * dt;
    pitch = Clamp(pitch + in.lookPitch * dt, -1.4f, 1.4f);

    Vector3 wallN{ 0.f, 0.f, 0.f };
    float wallTopY = 0.f;
    const bool nearWall = world.WallContact(position, halfExtents, wallN, wallTopY);
    const bool wantClimb = in.climb && nearWall && stamina > 0.f;

    if (wantClimb)
    {
        sprinting = false;
        gliding = false;

        if (in.jump) // leap off the wall
        {
            velocity = Vector3{ wallN.x * 8.f, 9.f, wallN.z * 8.f };
            climbing = false;
            grounded = false;
        }
        else if (in.moveY > 0.f && position.y >= wallTopY - 1.0f)
        {
            // Reached the top while climbing up → mantle onto the surface, just inside the edge.
            position.x -= wallN.x * (halfExtents.x + 0.4f);
            position.z -= wallN.z * (halfExtents.z + 0.4f);
            position.y = wallTopY + halfExtents.y - 0.02f; // slight overlap so collision grounds us
            velocity = Vector3{ 0.f, 0.f, 0.f };
            climbing = false;
        }
        else
        {
            climbing = true;
            grounded = false;
            const Vector3 tangent{ -wallN.z, 0.f, wallN.x }; // horizontal, along the wall
            velocity.x = tangent.x * in.moveX * climbSpeed - wallN.x * 1.5f; // strafe + stick to wall
            velocity.z = tangent.z * in.moveX * climbSpeed - wallN.z * 1.5f;
            velocity.y = in.moveY * climbSpeed;                              // W up / S down
        }

        stamina = fmaxf(0.f, stamina - drainRate * dt);
        regenTimer = regenDelay;
    }
    else
    {
        climbing = false;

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

        // Releasing the glide key (or landing) re-arms gliding after exhaustion,
        // so a sliver of regenerated stamina can't auto-restart glide while held.
        if (!in.glide || grounded)
        {
            glideLatched = false;
        }

        gliding = in.glide && !grounded && velocity.y < 0.f && stamina > 0.f && !glideLatched;
        if (gliding && velocity.y < -glideFall)
        {
            velocity.y = -glideFall;
        }

        if (sprinting || gliding)
        {
            stamina = fmaxf(0.f, stamina - drainRate * dt);
            if (gliding && stamina <= 0.f)
            {
                glideLatched = true; // exhausted mid-glide → no auto-resume until key released/land
            }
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
