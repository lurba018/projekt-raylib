#include "simulation.h"

static Cell grid[GRID_HEIGHT][GRID_WIDTH];
static Color pixelBuffer[GRID_HEIGHT * GRID_WIDTH];

void Sim_Init(){
    for(int y = 0; y<GRID_HEIGHT; y++){
        for(int x = 0; x<GRID_WIDTH; x++){
            grid[y][x].type = MAT_EMPTY;
            grid[y][x].color = (Color){20,20,25,255};
        }
    }
}

void Sim_Draw(Texture2D targetTexture){
    for(int y = 0; y<GRID_HEIGHT; y++){
        for(int x = 0; x<GRID_WIDTH; x++){
            pixelBuffer[y * GRID_WIDTH + x] = grid[y][x].color;
        }
    }

    UpdateTexture(targetTexture, pixelBuffer);
    DrawTextureEx(targetTexture, (Vector2){0,0}, 0.0f, (float)CELL_SIZE, WHITE);
}