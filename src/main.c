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

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();
        int gx = (int)(mousePos.x / CELL_SIZE);
        int gy = (int)(mousePos.y / CELL_SIZE);
        float mouseWheelMovement = GetMouseWheelMove();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Sim_SpawnSand(gx, gy, brushRadiusCells);
        }

        Sim_Update();

        if(mouseWheelMovement>0 && brushRadiusCells<=10){
            brushRadiusCells++;
        }else if(mouseWheelMovement<0 && brushRadiusCells>1){
            brushRadiusCells--;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        Sim_Draw(simTexture);

        DrawCircleLines((int)mousePos.x, (int)mousePos.y, (float)(brushRadiusCells * CELL_SIZE), WHITE);

        EndDrawing();
    }

    UnloadTexture(simTexture);
    CloseWindow();
    return 0;
}