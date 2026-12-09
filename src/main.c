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

    int brushRadiusCells = 3;
    MaterialType currentMaterial = MAT_SAND;
    const char *tekst = "Wybrany material: piasek (1)";

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();
        int gx = (int)(mousePos.x / CELL_SIZE);
        int gy = (int)(mousePos.y / CELL_SIZE);

        if (IsKeyPressed(KEY_ONE)) {
            currentMaterial = MAT_SAND;
            tekst = "Wybrany material: piasek (1)";
        } else if (IsKeyPressed(KEY_TWO)) {
            currentMaterial = MAT_STONE;
            tekst = "Wybrany material: kamien (2)";
        }

        if(IsKeyPressed(KEY_C)){
            clean();
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Sim_SpawnMaterial(currentMaterial, gx, gy, brushRadiusCells);
        }

        Sim_Update();

        BeginDrawing();
        ClearBackground(BLACK);
        Sim_Draw(simTexture);

        DrawText(tekst, 8, 8, 16, WHITE);
        DrawCircleLines((int)mousePos.x, (int)mousePos.y, (float)(brushRadiusCells * CELL_SIZE), WHITE);

        EndDrawing();
    }

    UnloadTexture(simTexture);
    CloseWindow();
    return 0;
}