#include "pch.h"
#include "framework.h"
#include "InputController.h"
#include "CameraManager.h"

#include "Game.h"

#include "raylib.h"

void Game::Run()
{
	InputController inputController;
	CameraManager cameraManager;
	Camera camera;

	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(800, 600, "Hello Raylib");

	Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		InputController::InputSnapshot inputs = inputController.capture();
		cameraManager.update(inputs, 0, &camera);
		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(RAYWHITE);

		BeginMode3D(cameraManager.getCamera3D());
		DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
		DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);

		DrawGrid(10, 1.0f);
		EndMode3D();

		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
}
