#ifndef SIMULATION_H
#define SIMULATION_H

#include "raylib.h"

#define GRID_WIDTH 200
#define GRID_HEIGHT 150
#define CELL_SIZE 4

typedef enum {
    MAT_EMPTY = 0
} MaterialType;

typedef struct
{
    MaterialType type;
    Color color;
} Cell;

void Sim_Init();
void Sim_Draw(Texture2D targetTexture);

#endif