#pragma once

#include "random.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    float altitude;
    float temperature;
    float water;
    struct {
        float x;
        float y;
    } flow;
    struct {
        float x;
        float y;
    } sediment;
} TerrainVoxel;

typedef struct {
    uint16_t width;
    uint16_t height;
    float scale;
    Simplex simplex;
    TerrainVoxel* voxels;
} TerrainModel;

void Terrain_Init(TerrainModel* model, PCG32* rng, int width, int height);
void Terrain_Gen(TerrainModel* model);
void Terrain_Update(TerrainModel* model);
void Terrain_Destroy(TerrainModel* model);

static inline TerrainVoxel* Terrain_GetVoxelAt(const TerrainModel* model, int gridx, int gridy) {
    if (gridx < 0 || gridy < 0 || gridx >= model->width || gridy >= model->height) {
        return NULL;
    }
    return &model->voxels[model->width * gridy + gridx];
}

static inline TerrainVoxel* Terrain_GetNeighbor(const TerrainModel* model, int x, int y, int neighbor) {
    switch (neighbor) {
    case 0:
        return Terrain_GetVoxelAt(model, x + 1, y);
    case 1:
        return Terrain_GetVoxelAt(model, x, y - 1);
    case 2:
        return Terrain_GetVoxelAt(model, x - 1, y);
    case 3:
        return Terrain_GetVoxelAt(model, x, y + 1);
    default:
        return NULL;
    }
}

static inline int Terrain_ComplimentaryNeighbor(int neighbor) {
    switch (neighbor) {
    case 0:
        return 2;
    case 1:
        return 3;
    case 2:
        return 0;
    case 3:
        return 1;
    default:
        return neighbor;
    }
}
