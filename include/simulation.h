#ifndef SIMULATION_H
#define SIMULATION_H

#include "raylib.h"
#include <stdbool.h>

#define GRID_WIDTH 200
#define GRID_HEIGHT 150
#define CELL_SIZE 4
#define GROUND_HEIGHT 12

typedef enum {
    MAT_EMPTY = 0,
    MAT_GROUND,
    MAT_SAND,
    MAT_STONE
} MaterialType;

typedef struct {
    MaterialType type;
    Color color;
    bool updated;
} Cell;

void Sim_Init(void);
void Sim_Update(void);
void Sim_Draw(Texture2D targetTexture);
void Sim_SpawnMaterial(MaterialType mat, int gridX, int gridY, int radiusCells);
void clean();

#endif