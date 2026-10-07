#include <raylib.h>

int main()
{
    InitWindow(800, 600, "Xianxia Xiangqi");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);
        DrawText("RAYLIB OK!", 280, 280, 40, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}