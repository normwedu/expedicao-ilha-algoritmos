#include "raylib.h"

int main() {
    InitWindow(800, 600, "Teste Janela Raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawRectangle(50, 90, 400, 200, BLUE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
