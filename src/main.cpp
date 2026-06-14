// The Wayfarer's Atlas — prototype entry point (raylib).
//
// Two modes:
//   - normal: opens a 3D window, third-person explorer over procedurally generated islands
//   - headless (WAYFARER_HEADLESS=1 or --headless): runs sim + procgen + collision with NO
//     window, so it can be built and verified on a machine without a display (and in CI).
#include "raylib.h"
#include "raymath.h"
#include "Player.h"
#include "World.h"

#include <cmath>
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

// Place the player standing just above the top of the first island.
static void SpawnOnFirstIsland(Player& player, const World& world, float extraHeight)
{
    if (world.Islands().empty()) return;
    const Island& a = world.Islands()[0];
    const Vector3 top{ a.pos.x, a.pos.y + a.height * 0.5f + player.halfExtents.y + extraHeight, a.pos.z };
    player.position = top;
    player.spawn = top;
}

static int RunHeadless()
{
    World world;
    world.Generate(1337, 40);
    if (world.Islands().size() != 40)
    {
        printf("[headless] FAIL: expected 40 islands\n");
        return 1;
    }

    Player player;
    SpawnOnFirstIsland(player, world, 3.0f); // start above the island; should fall and land

    PlayerInput in; // no input — just gravity + collision
    for (int i = 0; i < 300; ++i)
    {
        player.Update(in, 1.0f / 60.0f, world);
    }

    const Island& a = world.Islands()[0];
    const float restY = a.pos.y + a.height * 0.5f + player.halfExtents.y;
    printf("[headless] seed=%llu islands=%zu grounded=%d y=%.3f expected=%.3f\n",
           static_cast<unsigned long long>(world.Seed()), world.Islands().size(),
           player.grounded ? 1 : 0, player.position.y, restY);

    if (!player.grounded)
    {
        printf("[headless] FAIL: not grounded after settling\n");
        return 1;
    }
    if (fabsf(player.position.y - restY) > 0.1f)
    {
        printf("[headless] FAIL: not resting on island top\n");
        return 1;
    }

    // Strafe direction: facing +Z (yaw 0), D (moveX=+1) must move the player to their
    // right, which is -X in this right-handed world. Guards against A/D inversion.
    {
        World empty;
        empty.Generate(1, 0); // no islands → isolate horizontal movement
        Player p;
        p.position = Vector3{ 0.f, 50.f, 0.f };
        p.yaw = 0.f;
        PlayerInput strafe;
        strafe.moveX = 1.f; // D
        p.Update(strafe, 1.0f / 60.0f, empty);
        if (p.position.x >= 0.f)
        {
            printf("[headless] FAIL: D should move -X at yaw 0 (A/D inverted)\n");
            return 1;
        }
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
    SpawnOnFirstIsland(player, world, 1.0f);

    Camera3D cam{};
    cam.up = Vector3{ 0.f, 1.f, 0.f };
    cam.fovy = 60.f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        player.Update(GatherInput(), dt, world);

        // Third-person camera trailing the player.
        const Vector3 fwd{ sinf(player.yaw), 0.f, cosf(player.yaw) };
        cam.target = Vector3Add(player.position, Vector3{ 0.f, 1.0f, 0.f });
        cam.position = Vector3Subtract(cam.target, Vector3Scale(fwd, 8.f));
        cam.position.y += 3.f;

        BeginDrawing();
        ClearBackground(Color{ 170, 200, 230, 255 });

        BeginMode3D(cam);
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
        DrawText(TextFormat("islands: %d   seed: %llu   %s",
                            static_cast<int>(world.Islands().size()),
                            static_cast<unsigned long long>(world.Seed()),
                            player.grounded ? "grounded" : "airborne"),
                 10, 36, 20, DARKGRAY);
        DrawFPS(screenW - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
