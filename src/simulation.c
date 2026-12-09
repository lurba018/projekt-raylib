#include "simulation.h"

static Cell grid[GRID_HEIGHT][GRID_WIDTH];
static Color pixelBuffer[GRID_WIDTH * GRID_HEIGHT];

static bool InBounds(int x, int y) {
    return x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT;
}

static Color SandColor(void) {
    int delta = GetRandomValue(-14, 14);
    unsigned char r = (unsigned char)(232 + delta);
    unsigned char g = (unsigned char)(196 + delta);
    unsigned char b = (unsigned char)(104 + delta / 2);
    return (Color){r, g, b, 255};
}

static Color StoneColor(void) {
    int delta = GetRandomValue(-10, 10);
    unsigned char shade = (unsigned char)(125 + delta);
    return (Color){shade, shade, (unsigned char)(shade + 5), 255};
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

void Sim_SpawnMaterial(MaterialType mat, int gridX, int gridY, int radiusCells) {
    if (mat != MAT_SAND && mat != MAT_STONE) {
        return;
    }

    int rSq = radiusCells * radiusCells;

    for (int dy = -radiusCells; dy <= radiusCells; dy++) {
        for (int dx = -radiusCells; dx <= radiusCells; dx++) {
            if (dx * dx + dy * dy <= rSq) {
                int nx = gridX + dx;
                int ny = gridY + dy;
                if (InBounds(nx, ny) && grid[ny][nx].type == MAT_EMPTY) {
                    grid[ny][nx].type = mat;
                    grid[ny][nx].color = (mat == MAT_SAND) ? SandColor() : StoneColor();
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
        bool leftToRight = (GetRandomValue(0, 1) == 0);

        for (int i = 0; i < GRID_WIDTH; i++) {
            int x = leftToRight ? i : (GRID_WIDTH - 1 - i);

            if (grid[y][x].updated || grid[y][x].type != MAT_SAND) {
                continue;
            }

            int dir = (GetRandomValue(0, 1) == 0) ? -1 : 1;

            if (grid[y + 1][x].type == MAT_EMPTY) {
                grid[y + 1][x] = grid[y][x];
                grid[y + 1][x].updated = true;
                grid[y][x].type = MAT_EMPTY;
                grid[y][x].color = EmptyColor();
                grid[y][x].updated = true;
            } else if (InBounds(x + dir, y + 1) && grid[y + 1][x + dir].type == MAT_EMPTY) {
                grid[y + 1][x + dir] = grid[y][x];
                grid[y + 1][x + dir].updated = true;
                grid[y][x].type = MAT_EMPTY;
                grid[y][x].color = EmptyColor();
                grid[y][x].updated = true;
            } else if (InBounds(x - dir, y + 1) && grid[y + 1][x - dir].type == MAT_EMPTY) {
                grid[y + 1][x - dir] = grid[y][x];
                grid[y + 1][x - dir].updated = true;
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

void clean(){
    Sim_Init();
}