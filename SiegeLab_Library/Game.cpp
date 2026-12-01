#include "pch.h"
#include "framework.h"
#include "InputController.h"
#include "CameraManager.h"
#include "Launcher.h"
#include "PhysicsWorld.h"
#include "SceneObjects.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"

#include "Game.h"
#include "raylib.h"
#include "raymath.h"

namespace
{
    constexpr float   BarrelLength   = 2.f;
    const     Vector3 LauncherOrigin = { 0.f, 0.4f, 0.f };

    EntityId createProjectile(SceneObjects& scene, ProjectileKind kind)
    {
        if (kind == ProjectileKind::Heavy)
            return scene.createEntity<HeavyProjectile>();
        return scene.createEntity<StandardProjectile>();
    }

    void fireProjectile(SceneObjects& scene, PhysicsWorld& world, const ShotSettings& shot)
    {
        const EntityId id = createProjectile(scene, shot.projectileKind);
        if (id.slot < 0)
            return;                                  // scène pleine

        auto* projectile = dynamic_cast<Projectile*>(scene.get(id));
        projectile->fire(shot);
        projectile->registerPhysics(world);
    }

    void drawLauncher(const Launcher& launcher)
    {
        const ShotSettings shot = launcher.shotSettings();
        const Vector3 barrelEnd = Vector3Add(shot.origin, Vector3Scale(shot.direction, BarrelLength));

        DrawSphere(shot.origin, 0.4f, DARKGRAY);
        DrawCylinderEx(shot.origin, barrelEnd, 0.2f, 0.2f, 12, GRAY);
    }

    void drawHud(const Launcher& launcher)
    {
        DrawText(TextFormat("Azimut : %.0f deg", launcher.yawDegrees()),      10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Elevation : %.0f deg", launcher.pitchDegrees()), 10, 35, 20, DARKGRAY);
        DrawText(TextFormat("Vitesse : %.1f m/s", launcher.speed()),          10, 60, 20, DARKGRAY);
        DrawText("Espace : tirer", 10, 85, 20, DARKGRAY);
    }
}

void Game::Run()
{
    InputController inputController;
    CameraManager   cameraManager;
    Launcher        launcher(LauncherOrigin);
    PhysicsWorld    world;          // déclaré AVANT la scène : détruit APRÈS elle
    SceneObjects    scene;          // son destructeur désenregistre auprès du monde

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Siege Lab");

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        InputController::InputSnapshot inputs = inputController.capture();
        cameraManager.update(inputs, deltaTime);
        launcher.aim(inputs, deltaTime);

        if (IsKeyPressed(KEY_SPACE))        // Pressed = un seul tir même si Espace est maintenu
            fireProjectile(scene, world, launcher.shotSettings());

        world.step(deltaTime);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cameraManager.getCamera3D());
        DrawGrid(10, 1.f);
        drawLauncher(launcher);
        scene.drawAll();
        EndMode3D();
        drawHud(launcher);
        EndDrawing();
    }

    CloseWindow();
}