#include "include/raylib.h"
#define SEC 1000000
#include <unistd.h>
#include <stdio.h>

#define ABS(x) (x) > 0 ? x : -x
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
struct Position
{
    int x;
    int y;
    int z;
};
void decrease_posy(int *posy)
{
    (*posy - 10 < 0) ? (*posy = 0) : (*posy -= 10);
}
void increase_posy(int *posy, int sHeight)
{
    (*posy + 10 > sHeight) ? (*posy = sHeight) : (*posy += 10);
}
void decrease_posx(int *posx)
{
    (*posx - 10 < 0) ? (*posx = 0) : (*posx -= 10);
}
void increase_posx(int *posx, int sWidth)
{
    (*posx + 10 > sWidth) ? (*posx = sWidth) : (*posx += 10);
}
struct Position get_centre
    (const int sW, const int sH,
     const int minx, const int maxx,
     const int miny, const int maxy) 
{
    const double ratiox = (double)ABS(minx) / (double)(ABS(minx) + maxx);
    const double ratioy = (double)ABS(miny) / (double)(ABS(miny) + maxy);
    // 1.0 - ratioy since the top of the screen is 0 and the bottom is sH
    struct Position centre = {sW * ratiox, sH * (1.0 - ratioy), 0};
    return centre;
}
void draw_graph
    (const int sW, const int sH,
     struct Position origin,
     const int minx, const int maxx,
     const int miny, const int maxy) 
{
    // girth of the lines making up the axises
    const int girth = 4;
    // length of the ticks along the axises
    const int ticklen = 20;
    // x axis
    DrawRectangle(0, origin.y - girth / 2, sW, girth, BLACK);
    // y axis
    DrawRectangle(origin.x - girth / 2, 0, girth, sH, BLACK);
     
    // draw ticks along the x axis
    // origin to right side
    int j = 0;
    for (int i = origin.x - girth / 2; i < sW; i += sW / 10, j++)
    {
        DrawRectangle(i, origin.y - ticklen / 2, girth, ticklen, BLACK);
        DrawText(TextFormat("%d", j), i, origin.y-ticklen/2 + 20, 20, BLACK);
    }
    // origin to left side
    j = 0;
    for (int i = origin.x - girth / 2; i > 0; i -= sW / 10, j--)
    {
        DrawRectangle(i, origin.y - ticklen / 2, girth, ticklen, BLACK);
        DrawText(TextFormat("%d", j), i, origin.y-ticklen/2 + 20, 20, BLACK);
    }
    // draw ticks along the y axis
    // origin down
    j = 0;
    for (int i = origin.y - girth / 2; i < sH; i += sH / 10, j--)
    {
        DrawRectangle(origin.x - ticklen / 2, i, ticklen, girth, BLACK);
        if (j != 0)
            DrawText(TextFormat("%d", j), origin.x - ticklen / 2 - 20, i, 20, BLACK);
    }
    // origin up
    j = 0;
    for (int i = origin.y - girth / 2; i > 0; i -= sH / 10, j++)
    {
        DrawRectangle(origin.x - ticklen / 2, i, ticklen, girth, BLACK);
        if (j != 0)
            DrawText(TextFormat("%d", j), origin.x - ticklen / 2 - 20, i, 20, BLACK);
    }
}
int main(void)
{
    // Initialization
    const int monitor = GetCurrentMonitor();
    InitWindow(800, 600, "Plotter");
    //SetWindowSize(sWidth, sHeight);
    ToggleFullscreen();
    const int sWidth  = GetMonitorWidth(monitor);
    const int sHeight = GetMonitorHeight(monitor);
    printf("monitor : %d\nsw : %d\nsh : %d\n", monitor, sWidth, sHeight);

    SetTargetFPS(60);
    const struct Position default_centre = get_centre(sWidth, sHeight, -7, 10, -4, 10);
    struct Position origin = default_centre;

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // logic
        
        // cube position
        if (IsKeyDown(KEY_R)) origin = default_centre;
        if (IsKeyDown(KEY_W)) decrease_posy(&origin.y);
        if (IsKeyDown(KEY_S)) increase_posy(&origin.y, sHeight);
        if (IsKeyDown(KEY_A)) decrease_posx(&origin.x);
        if (IsKeyDown(KEY_D)) increase_posx(&origin.x, sWidth);

        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawText("Press 'R' to reset origin", 0, 0, 20, BLACK);
//            if (meow) {
//                DrawText("meow :3", sWidth / 2 - 200, sHeight / 2 + 100, 20, RED);
//            }
//            DrawRectangle(posx, posy, w, h, RED);

        draw_graph(sWidth, sHeight, origin, -7, 10, -4, 10);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
