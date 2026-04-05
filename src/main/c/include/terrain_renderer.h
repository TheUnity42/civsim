#pragma once

#include "raylib.h"
#include "terrain.h"

typedef struct {
    int style;
    Image buffer;
    Texture2D texture;
} TerrainRenderer;

void TerrainRenderer_Init(TerrainRenderer* renderer, TerrainModel* model);
void TerrainRenderer_Update(TerrainRenderer* renderer, TerrainModel* model);
void TerrainRenderer_Draw(TerrainRenderer* renderer, Vector2 position, float scale);
void TerrainRenderer_Destroy(TerrainRenderer* renderer);
