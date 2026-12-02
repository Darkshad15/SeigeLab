#include "pch.h"
#include "framework.h"
#include "InputController.h"
#include "CameraManager.h"
#include "Launcher.h"
#include "PhysicsWorld.h"
#include "SceneObjects.h"
#include "LevelBuilder.h"
#include "TrajectoryPredictor.h"
#include "StandardProjectile.h"
#include "HeavyProjectile.h"

#include "Game.h"
#include "raylib.h"

namespace
{
    constexpr float   PhysicsTimeStep  = 1.f / 60.f;
    const     Vector3 LauncherOrigin   = { -8.f, 0.4f, 0.f };   // en -X, face au pilier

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
        projectile->registerPhysics(id, world);
    }

    void drawLauncher(const Launcher& launcher)
    {
        const ShotSettings shot = launcher.shotSettings();
        DrawSphere(LauncherOrigin, 0.4f, DARKGRAY);
        DrawCylinderEx(LauncherOrigin, shot.origin, 0.2f, 0.2f, 12, GRAY);
    }

    void drawTrajectory(const TrajectoryPredictor& predictor, const Launcher& launcher)
    {
        const std::vector<::Vector3> path = predictor.predictUntilFirstContact(launcher.shotSettings());
        for (std::size_t i = 1; i < path.size(); ++i)
            DrawLine3D(path[i - 1], path[i], PURPLE);
    }

    void drawHud(const Launcher& launcher)
    {
        DrawText(TextFormat("Azimut : %.0f deg", launcher.yawDegrees()),      10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Elevation : %.0f deg", launcher.pitchDegrees()), 10, 35, 20, DARKGRAY);
        DrawText(TextFormat("Vitesse : %.1f m/s", launcher.speed()),          10, 60, 20, DARKGRAY);
        DrawText("Espace : tirer", 10, 85, 20, DARKGRAY);
    }

    cyclone::CollisionPlane makeGroundPlane()
    {
        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0, 1, 0);   // vecteur explicite (X/Y échangés dans la lib)
        ground.offset = 0;
        return ground;
    }
}

void Game::Run()
{
    InputController     inputController;
    CameraManager       cameraManager;
    Launcher            launcher(LauncherOrigin);
    TrajectoryPredictor predictor;
    PhysicsWorld        world;      // détruit en dernier
    SceneObjects        scene;      // son destructeur désenregistre auprès du monde

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1000, 700, "Siege Lab");

    scene.bindPhysics(&world);
    world.registerPlane(makeGroundPlane());
    LevelBuilder::buildPillarCube(scene, world);

    float physicsTimeBank = 0.f;    // temps écoulé pas encore simulé

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        InputController::InputSnapshot inputs = inputController.capture();
        cameraManager.update(inputs, deltaTime);
        launcher.aim(inputs, deltaTime);

        if (IsKeyPressed(KEY_SPACE))
            fireProjectile(scene, world, launcher.shotSettings());

        physicsTimeBank += deltaTime;
        while (physicsTimeBank >= PhysicsTimeStep)
        {
            world.step(PhysicsTimeStep);
            physicsTimeBank -= PhysicsTimeStep;
        }
        scene.updateAll(deltaTime);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(cameraManager.getCamera3D());
        DrawGrid(20, 1.f);
        drawLauncher(launcher);
        drawTrajectory(predictor, launcher);
        scene.drawAll();
        EndMode3D();
        drawHud(launcher);
        EndDrawing();
    }

    CloseWindow();
}