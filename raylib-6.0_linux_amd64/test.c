#include "include/raylib.h"
#include <stdio.h>

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
void decrease_posy(int *posy) {
    (*posy - 10 < 0) ? (*posy = 0) : (*posy -= 10);
}
void increase_posy(int *posy, int sHeight) {
    (*posy + 10 > sHeight) ? (*posy = sHeight) : (*posy += 10);
}
void decrease_posx(int *posx) {
    (*posx - 10 < 0) ? (*posx = 0) : (*posx -= 10);
}
void increase_posx(int *posx, int sWidth) {
    (*posx + 10 > sWidth) ? (*posx = sWidth) : (*posx += 10);
}
int main(void)
{
    // Initialization
    const int monitor = GetCurrentMonitor();
    InitWindow(800, 600, "raylib [core] example - basic window");
    //SetWindowSize(sWidth, sHeight);
    ToggleFullscreen();
    const int sWidth  = GetMonitorWidth(monitor);
    const int sHeight = GetMonitorHeight(monitor);
    printf("monitor : %d\nsw : %d\nsh : %d\n", monitor, sWidth, sHeight);

    SetTargetFPS(60);
    bool draw_sex = false;
    int posx = 200;
    int posy = 200;
    const int w = 30;
    const int h = 30;

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // logic
        
        if (IsKeyDown(KEY_Q)) draw_sex = true;
        // cube position
        if (IsKeyDown(KEY_W)) decrease_posy(&posy);
        if (IsKeyDown(KEY_S)) increase_posy(&posy, sHeight);
        if (IsKeyDown(KEY_A)) decrease_posx(&posx);
        if (IsKeyDown(KEY_D)) increase_posx(&posx, sWidth);

        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("hello", sWidth / 2 - 200, sHeight / 2, 20, LIGHTGRAY);
            if (draw_sex) {
                DrawText("sex gaming!", sWidth / 2 - 200, sHeight / 2 + 100, 20, RED);
            }
            DrawRectangle(posx, posy, w, h, RED);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
