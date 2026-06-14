// The Wayfarer's Atlas — prototype entry point (raylib).
//
// Two modes:
//   - normal: opens a 3D window, third-person explorer over procedurally generated islands
//   - headless (WAYFARER_HEADLESS=1 or --headless): runs sim + procgen with NO window,
//     so it can be built and verified on a machine without a display (and in CI).
#include "raylib.h"
#include "raymath.h"
#include "Player.h"
#include "World.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

static PlayerInput GatherInput()
{
    PlayerInput in;
    if (IsKeyDown(KEY_W)) in.moveY += 1.f;
    if (IsKeyDown(KEY_S)) in.moveY -= 1.f;
    if (IsKeyDown(KEY_D)) in.moveX += 1.f;
    if (IsKeyDown(KEY_A)) in.moveX -= 1.f;
    in.sprint = IsKeyDown(KEY_LEFT_SHIFT);
    in.jump = IsKeyPressed(KEY_SPACE);

    const Vector2 md = GetMouseDelta();
    in.lookYaw = -md.x * 0.20f;
    in.lookPitch = -md.y * 0.20f;
    return in;
}

static int RunHeadless()
{
    World world;
    world.Generate(1337, 40);

    Player player;
    PlayerInput in;
    in.moveY = 1.f; // walk forward
    for (int i = 0; i < 120; ++i)
    {
        player.Update(in, 1.0f / 60.0f);
    }

    printf("[headless] seed=%llu islands=%zu player=(%.2f, %.2f, %.2f)\n",
           static_cast<unsigned long long>(world.Seed()),
           world.Islands().size(),
           player.position.x, player.position.y, player.position.z);

    if (world.Islands().size() != 40)
    {
        printf("[headless] FAIL: expected 40 islands\n");
        return 1;
    }
    if (player.position.z <= 0.f)
    {
        printf("[headless] FAIL: forward input did not move player +Z\n");
        return 1;
    }
    printf("[headless] OK\n");
    return 0;
}

int main(int argc, char** argv)
{
    if (getenv("WAYFARER_HEADLESS") || (argc > 1 && strcmp(argv[1], "--headless") == 0))
    {
        return RunHeadless();
    }

    const int screenW = 1280;
    const int screenH = 720;
    InitWindow(screenW, screenH, "The Wayfarer's Atlas (prototype)");
    SetTargetFPS(60);
    DisableCursor();

    World world;
    world.Generate(1337, 40);

    Player player;

    Camera3D cam{};
    cam.up = Vector3{ 0.f, 1.f, 0.f };
    cam.fovy = 60.f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        player.Update(GatherInput(), dt);

        // Third-person camera trailing the player.
        const Vector3 fwd{ sinf(player.yaw), 0.f, cosf(player.yaw) };
        cam.target = Vector3Add(player.position, Vector3{ 0.f, 1.5f, 0.f });
        cam.position = Vector3Subtract(cam.target, Vector3Scale(fwd, 8.f));
        cam.position.y += 3.f;

        BeginDrawing();
        ClearBackground(Color{ 170, 200, 230, 255 });

        BeginMode3D(cam);
        DrawGrid(100, 4.0f);
        for (const Island& isl : world.Islands())
        {
            DrawCube(isl.pos, isl.radius, isl.height, isl.radius, isl.color);
            DrawCubeWires(isl.pos, isl.radius, isl.height, isl.radius, Fade(BLACK, 0.25f));
        }
        DrawCapsule(Vector3Subtract(player.position, Vector3{ 0.f, 1.f, 0.f }),
                    Vector3Add(player.position, Vector3{ 0.f, 1.f, 0.f }),
                    0.5f, 8, 4, ORANGE);
        EndMode3D();

        DrawText("WASD move | Shift sprint | Space jump | mouse look | ESC quit", 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("islands: %d   seed: %llu", static_cast<int>(world.Islands().size()),
                            static_cast<unsigned long long>(world.Seed())),
                 10, 36, 20, DARKGRAY);
        DrawFPS(screenW - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
