#include "simulation.h"

static Cell grid[GRID_HEIGHT][GRID_WIDTH];
static Color pixelBuffer[GRID_HEIGHT * GRID_WIDTH];

static bool InBounds(int x, int y) {
    return x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT;
}

static Color EmptyColor(void) {
    return (Color){20, 20, 25, 255};
}

void Sim_Init(void) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        bool isGround = y >= (GRID_HEIGHT - GROUND_HEIGHT);
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x].type = isGround ? MAT_GROUND : MAT_EMPTY;
            grid[y][x].color = isGround ? (Color){90, 90, 96, 255} : EmptyColor();
            grid[y][x].updated = false;
        }
    }
}

void Sim_SpawnSand(int gridX, int gridY, int radiusCells) {
    int rSq = radiusCells * radiusCells;

    for (int dy = -radiusCells; dy <= radiusCells; dy++) {
        for (int dx = -radiusCells; dx <= radiusCells; dx++) {
            if (dx * dx + dy * dy <= rSq) {
                int nx = gridX + dx;
                int ny = gridY + dy;
                if (InBounds(nx, ny) && grid[ny][nx].type == MAT_EMPTY) {
                    grid[ny][nx].type = MAT_SAND;
                    grid[ny][nx].color = (Color){232, 196, 104, 255};
                    grid[ny][nx].updated = false;
                }
            }
        }
    }
}

void Sim_Update(void) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x].updated = false;
        }
    }

    for (int y = GRID_HEIGHT - 2; y >= 0; y--) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            if (grid[y][x].updated || grid[y][x].type != MAT_SAND) {
                continue;
            }

            if (grid[y + 1][x].type == MAT_EMPTY) {
                grid[y + 1][x] = grid[y][x];
                grid[y + 1][x].updated = true;
                grid[y][x].type = MAT_EMPTY;
                grid[y][x].color = EmptyColor();
                grid[y][x].updated = true;
            } else if (x > 0 && grid[y + 1][x - 1].type == MAT_EMPTY) {
                grid[y + 1][x - 1] = grid[y][x];
                grid[y + 1][x - 1].updated = true;
                grid[y][x].type = MAT_EMPTY;
                grid[y][x].color = EmptyColor();
                grid[y][x].updated = true;
            } else if (x < GRID_WIDTH - 1 && grid[y + 1][x + 1].type == MAT_EMPTY) {
                grid[y + 1][x + 1] = grid[y][x];
                grid[y + 1][x + 1].updated = true;
                grid[y][x].type = MAT_EMPTY;
                grid[y][x].color = EmptyColor();
                grid[y][x].updated = true;
            }
        }
    }
}

void Sim_Draw(Texture2D targetTexture) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            pixelBuffer[y * GRID_WIDTH + x] = grid[y][x].color;
        }
    }

    UpdateTexture(targetTexture, pixelBuffer);
    DrawTextureEx(targetTexture, (Vector2){0, 0}, 0.0f, (float)CELL_SIZE, WHITE);
}