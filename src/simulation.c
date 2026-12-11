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

static Color WaterColor(){
    int delta = GetRandomValue(-12, 12);
    unsigned char r = (unsigned char)(48 + delta / 2);
    unsigned char g = (unsigned char)(135 + delta);
    unsigned char b = (unsigned char)(220 + delta);
    return (Color){r, g, b, 255};
}

static Color EmptyColor(void) {
    return (Color){20, 20, 25, 255};
}

static Color MaterialColor(MaterialType mat) {
    switch (mat) {
        case MAT_SAND:
            return SandColor();
        case MAT_STONE:
            return StoneColor();
        case MAT_WATER:
            return WaterColor();
        case MAT_GROUND:
            return (Color){90, 90, 96, 255};
        case MAT_EMPTY:
        default:
            return EmptyColor();
    }
}

static void SwapCells(int ax, int ay, int bx, int by) {
    Cell temp = grid[ay][ax];
    grid[ay][ax] = grid[by][bx];
    grid[by][bx] = temp;

    grid[ay][ax].updated = true;
    grid[by][bx].updated = true;
}

static bool CanSandDisplace(MaterialType target) {
    return target == MAT_EMPTY || target == MAT_WATER;
}

static void MoveCell(int fromX, int fromY, int toX, int toY) {
    grid[toY][toX] = grid[fromY][fromX];
    grid[toY][toX].updated = true;

    grid[fromY][fromX].type = MAT_EMPTY;
    grid[fromY][fromX].color = EmptyColor();
    grid[fromY][fromX].updated = true;
}

void Sim_Init(void) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        bool isGround = y >= (GRID_HEIGHT - GROUND_HEIGHT);
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x].type = isGround ? MAT_GROUND : MAT_EMPTY;
            grid[y][x].color = isGround ? MaterialColor(MAT_GROUND) : EmptyColor();
            grid[y][x].updated = false;
        }
    }
}

void Sim_SpawnMaterial(MaterialType mat, int gridX, int gridY, int radiusCells) {
    if (mat != MAT_EMPTY && mat != MAT_SAND && mat != MAT_STONE && mat != MAT_WATER) {
        return;
    }

    int rSq = radiusCells * radiusCells;

    for (int dy = -radiusCells; dy <= radiusCells; dy++) {
        for (int dx = -radiusCells; dx <= radiusCells; dx++) {
            if (dx * dx + dy * dy <= rSq) {
                int nx = gridX + dx;
                int ny = gridY + dy;
                if (!InBounds(nx, ny) || grid[ny][nx].type == MAT_GROUND) {
                    continue;
                }

                if (mat == MAT_EMPTY) {
                    grid[ny][nx].type = MAT_EMPTY;
                    grid[ny][nx].color = EmptyColor();
                    grid[ny][nx].updated = false;
                } else if (grid[ny][nx].type == MAT_EMPTY) {
                    grid[ny][nx].type = mat;
                    grid[ny][nx].color = MaterialColor(mat);
                    grid[ny][nx].updated = false;
                }
            }
        }
    }
}

static void UpdateSand(int x, int y) {
    int dir = (GetRandomValue(0, 1) == 0) ? -1 : 1;

    if (y + 1 < GRID_HEIGHT && CanSandDisplace(grid[y + 1][x].type)) {
        SwapCells(x, y, x, y + 1);
    } else if (InBounds(x + dir, y + 1) && CanSandDisplace(grid[y + 1][x + dir].type)) {
        SwapCells(x, y, x + dir, y + 1);
    } else if (InBounds(x - dir, y + 1) && CanSandDisplace(grid[y + 1][x - dir].type)) {
        SwapCells(x, y, x - dir, y + 1);
    }
}

static void UpdateWater(int x, int y) {
    int dir = (GetRandomValue(0, 1) == 0) ? -1 : 1;

    if (y + 1 < GRID_HEIGHT && grid[y + 1][x].type == MAT_EMPTY) {
        MoveCell(x, y, x, y + 1);
        return;
    }

    if (InBounds(x + dir, y + 1) && grid[y + 1][x + dir].type == MAT_EMPTY) {
        MoveCell(x, y, x + dir, y + 1);
        return;
    }

    if (InBounds(x - dir, y + 1) && grid[y + 1][x - dir].type == MAT_EMPTY) {
        MoveCell(x, y, x - dir, y + 1);
        return;
    }

    int spread = 5;
    for (int step = 1; step <= spread; step++) {
        int nx = x + dir * step;
        if (!InBounds(nx, y)) {
            break;
        }
        if (grid[y][nx].type == MAT_EMPTY) {
            MoveCell(x, y, nx, y);
            return;
        }
        if (grid[y][nx].type != MAT_EMPTY) {
            break;
        }
    }

    for (int step = 1; step <= spread; step++) {
        int nx = x - dir * step;
        if (!InBounds(nx, y)) {
            break;
        }
        if (grid[y][nx].type == MAT_EMPTY) {
            MoveCell(x, y, nx, y);
            return;
        }
        if (grid[y][nx].type != MAT_EMPTY) {
            break;
        }
    }
}

void Sim_Update(void) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x].updated = false;
        }
    }

    for (int y = GRID_HEIGHT - 1; y >= 0; y--) {
        bool leftToRight = (GetRandomValue(0, 1) == 0);

        for (int i = 0; i < GRID_WIDTH; i++) {
            int x = leftToRight ? i : (GRID_WIDTH - 1 - i);

            if (grid[y][x].updated) {
                continue;
            }

            if (grid[y][x].type == MAT_SAND) {
                UpdateSand(x, y);
            } else if (grid[y][x].type == MAT_WATER) {
                UpdateWater(x, y);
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