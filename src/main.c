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
    bool paused = false;

    while (!WindowShouldClose()) {
        Vector2 mousePos = GetMousePosition();
        int gx = (int)(mousePos.x / CELL_SIZE);
        int gy = (int)(mousePos.y / CELL_SIZE);
        float mouseWheelMovement = GetMouseWheelMove();
        
        if (IsKeyPressed(KEY_ONE)) {
            currentMaterial = MAT_SAND;
            tekst = "Wybrany material: piasek (1)";
        } else if (IsKeyPressed(KEY_TWO)) {
            currentMaterial = MAT_STONE;
            tekst = "Wybrany material: kamien (2)";
        } else if (IsKeyPressed(KEY_THREE)){
            currentMaterial = MAT_WATER;
            tekst = "Wybrany material: woda (3)";
        } else if (IsKeyPressed(KEY_FOUR)) {
            currentMaterial = MAT_EMPTY;
            tekst = "Wybrany material: gumka (4)";
        }

        if(IsKeyPressed(KEY_C)){
            clean();
        }

        if(IsKeyPressed(KEY_P)){
            paused = !paused;
        }

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Sim_SpawnMaterial(currentMaterial, gx, gy, brushRadiusCells);
        } else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            Sim_SpawnMaterial(MAT_EMPTY, gx, gy, brushRadiusCells);
        }

        if(mouseWheelMovement > 0 && brushRadiusCells <= 10){
            brushRadiusCells++;
        }else if(mouseWheelMovement < 0 && brushRadiusCells>1){
            brushRadiusCells--;
        }

        if(!paused){
            Sim_Update();
        }
        

        BeginDrawing();
        ClearBackground(BLACK);
        Sim_Draw(simTexture);

        DrawText(tekst, 8, 8, 16, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 8, 28, 16, WHITE);
        if(paused){
            DrawText("PAUZA (P)", 8, 48, 16, YELLOW);
        }
        DrawCircleLines((int)mousePos.x, (int)mousePos.y, (float)(brushRadiusCells * CELL_SIZE), WHITE);

        EndDrawing();
    }

    UnloadTexture(simTexture);
    CloseWindow();
    return 0;
}