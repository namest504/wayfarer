// The Wayfarer's Atlas — prototype entry point (raylib).
//
// Two modes:
//   - normal: opens a 3D window, first/third-person explorer over procedural islands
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
    in.jump = IsKeyPressed(KEY_SPACE);  // tap → jump
    in.glide = IsKeyDown(KEY_SPACE);    // hold while falling → glide
    in.climb = IsKeyDown(KEY_LEFT_CONTROL); // hold against a wall → climb

    const Vector2 md = GetMouseDelta();
    in.lookYaw = -md.x * 0.20f;
    in.lookPitch = -md.y * 0.20f;
    return in;
}

static void SpawnOnFirstIsland(Player& player, const World& world, float extraHeight)
{
    if (world.Islands().empty()) return;
    const Island& a = world.Islands()[0];
    const Vector3 top{ a.pos.x, a.pos.y + a.height * 0.5f + player.halfExtents.y + extraHeight, a.pos.z };
    player.position = top;
    player.spawn = top;
}

// Look direction from yaw/pitch (shared by both camera modes).
static Vector3 LookDir(float yaw, float pitch)
{
    return Vector3{ sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch) };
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

    // 1) Falls and lands on the first island.
    Player player;
    SpawnOnFirstIsland(player, world, 3.0f);
    for (int i = 0; i < 300; ++i) player.Update(PlayerInput{}, 1.0f / 60.0f, world);

    const Island& a = world.Islands()[0];
    const float restY = a.pos.y + a.height * 0.5f + player.halfExtents.y;
    printf("[headless] seed=%llu islands=%zu grounded=%d y=%.3f expected=%.3f\n",
           static_cast<unsigned long long>(world.Seed()), world.Islands().size(),
           player.grounded ? 1 : 0, player.position.y, restY);
    if (!player.grounded || fabsf(player.position.y - restY) > 0.1f)
    {
        printf("[headless] FAIL: not resting on island top\n");
        return 1;
    }

    // 2) Strafe direction: D (moveX=+1) at yaw 0 moves -X (player's right).
    {
        World empty; empty.Generate(1, 0);
        Player p; p.position = Vector3{ 0.f, 50.f, 0.f };
        PlayerInput s; s.moveX = 1.f;
        p.Update(s, 1.0f / 60.0f, empty);
        if (p.position.x >= 0.f) { printf("[headless] FAIL: A/D inverted\n"); return 1; }
    }

    // 3) Glide slows descent and drains stamina (vs free fall).
    {
        World empty; empty.Generate(2, 0);
        Player g; g.position = Vector3{ 0.f, 200.f, 0.f };
        Player f; f.position = Vector3{ 0.f, 200.f, 0.f };
        PlayerInput gi; gi.glide = true;
        for (int i = 0; i < 60; ++i) { g.Update(gi, 1.0f / 60.0f, empty); f.Update(PlayerInput{}, 1.0f / 60.0f, empty); }
        printf("[headless] glide y=%.2f freefall y=%.2f stamina=%.1f\n", g.position.y, f.position.y, g.stamina);
        if (g.position.y <= f.position.y) { printf("[headless] FAIL: glide doesn't slow descent\n"); return 1; }
        if (g.stamina >= g.maxStamina)    { printf("[headless] FAIL: glide doesn't drain stamina\n"); return 1; }
    }

    // 4) Climb: against a wall + hold climb + up → ascend (and ideally mantle on top).
    {
        World w; w.Generate(7, 1);
        const Island& isl = w.Islands()[0];
        Player p;
        p.position = Vector3{ isl.pos.x + isl.radius * 0.5f + p.halfExtents.x + 0.05f, isl.pos.y, isl.pos.z };
        const float y0 = p.position.y;
        PlayerInput c; c.climb = true; c.moveY = 1.f;
        for (int i = 0; i < 60; ++i) p.Update(c, 1.0f / 60.0f, w);  // climb up + mantle
        for (int i = 0; i < 40; ++i) p.Update(PlayerInput{}, 1.0f / 60.0f, w); // settle on top

        const float topRest = isl.pos.y + isl.height * 0.5f + p.halfExtents.y;
        printf("[headless] climb y0=%.2f y1=%.2f grounded=%d topRest=%.2f\n",
               y0, p.position.y, p.grounded ? 1 : 0, topRest);
        if (p.position.y <= y0 + 1.0f) { printf("[headless] FAIL: climb didn't ascend\n"); return 1; }
        if (!p.grounded || fabsf(p.position.y - topRest) > 0.3f) { printf("[headless] FAIL: didn't mantle onto top\n"); return 1; }
    }

    // 5) Glide latch: after gliding to empty, holding glide must NOT re-engage as stamina trickles back.
    {
        World empty; empty.Generate(3, 0);
        Player p; p.position = Vector3{ 0.f, 800.f, 0.f }; // long fall
        PlayerInput g; g.glide = true;
        bool sawEmpty = false;
        int glidedAfterEmpty = 0;
        for (int i = 0; i < 900; ++i) // 15s
        {
            p.Update(g, 1.0f / 60.0f, empty);
            if (sawEmpty && p.gliding) glidedAfterEmpty++; // sawEmpty reflects a PRIOR frame
            if (p.stamina <= 0.01f) sawEmpty = true;
        }
        printf("[headless] glideLatch sawEmpty=%d glidedAfterEmpty=%d\n", sawEmpty ? 1 : 0, glidedAfterEmpty);
        if (!sawEmpty) { printf("[headless] FAIL: stamina never emptied while gliding\n"); return 1; }
        if (glidedAfterEmpty > 0) { printf("[headless] FAIL: glide re-engaged after exhaustion (flicker)\n"); return 1; }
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

    bool firstPerson = false;

    Camera3D cam{};
    cam.up = Vector3{ 0.f, 1.f, 0.f };
    cam.fovy = 60.f;
    cam.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        const float dt = GetFrameTime();
        if (IsKeyPressed(KEY_V)) firstPerson = !firstPerson;
        player.Update(GatherInput(), dt, world);

        const Vector3 look = LookDir(player.yaw, player.pitch);
        if (firstPerson)
        {
            cam.position = Vector3Add(player.position, Vector3{ 0.f, 0.6f, 0.f });
            cam.target = Vector3Add(cam.position, look);
        }
        else
        {
            cam.target = Vector3Add(player.position, Vector3{ 0.f, 1.0f, 0.f });
            cam.position = Vector3Subtract(cam.target, Vector3Scale(look, 8.f));
        }

        BeginDrawing();
        ClearBackground(Color{ 170, 200, 230, 255 });

        BeginMode3D(cam);
        for (const Island& isl : world.Islands())
        {
            DrawCube(isl.pos, isl.radius, isl.height, isl.radius, isl.color);
            DrawCubeWires(isl.pos, isl.radius, isl.height, isl.radius, Fade(BLACK, 0.25f));
        }
        if (!firstPerson)
        {
            Color body = ORANGE;
            if (player.climbing) body = YELLOW;
            else if (player.gliding) body = SKYBLUE;
            DrawCapsule(Vector3Subtract(player.position, Vector3{ 0.f, 1.f, 0.f }),
                        Vector3Add(player.position, Vector3{ 0.f, 1.f, 0.f }),
                        0.5f, 8, 4, body);
        }
        EndMode3D();

        DrawText("WASD move | Shift sprint | Space tap=jump/hold=glide | Ctrl climb | V camera | ESC", 10, 10, 20, DARKGRAY);
        const char* mode = player.climbing ? "CLIMBING"
                         : player.gliding ? "GLIDING"
                         : (player.grounded ? "grounded" : "airborne");
        DrawText(TextFormat("islands: %d   seed: %llu   %s   [%s]",
                            static_cast<int>(world.Islands().size()),
                            static_cast<unsigned long long>(world.Seed()),
                            mode, firstPerson ? "1st" : "3rd"),
                 10, 36, 20, DARKGRAY);

        // Stamina bar
        const float pct = player.stamina / player.maxStamina;
        DrawRectangle(10, 64, 204, 18, Fade(BLACK, 0.30f));
        DrawRectangle(12, 66, static_cast<int>(200.f * pct), 14, (pct > 0.3f) ? LIME : RED);
        DrawText("stamina", 222, 64, 18, DARKGRAY);

        DrawFPS(screenW - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
