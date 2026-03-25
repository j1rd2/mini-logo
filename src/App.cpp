#include "App.h"
#include "raylib.h"

void App::run() {
    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Turtle Interpreter");

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Turtle Interpreter - setup OK", 20, 20, 24, DARKGRAY);

        // Canvas area
        DrawRectangleLines(20, 60, 960, 500, LIGHTGRAY);

        // Command area
        DrawRectangleLines(20, 580, 960, 80, GRAY);
        DrawText("> ", 30, 607, 24, BLACK);

        // Turtle at home
        DrawCircle(500, 310, 8, GREEN);

        EndDrawing();
    }

    CloseWindow();
}