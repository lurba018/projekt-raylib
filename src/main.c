#include "raylib.h"
#include "simulation.h"

#define SCREEN_WIDTH (GRID_WIDTH * CELL_SIZE)
#define SCREEN_HEIGHT (GRID_HEIGHT * CELL_SIZE)

int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2D Material Sandbox");
    SetTargetFPS(60);

    Sim_Init();

    Image img = GenImageColor(GRID_WIDTH, GRID_HEIGHT, BLACK);
    Texture2D simTexture = LoadTextureFromImage(img);
    SetTextureFilter(simTexture, TEXTURE_FILTER_POINT);
    UnloadImage(img);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        Sim_Draw(simTexture);
        EndDrawing();
    }

    UnloadTexture(simTexture);
    CloseWindow();
    return 0;
}