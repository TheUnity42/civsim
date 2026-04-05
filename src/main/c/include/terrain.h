#pragma once

#include "random.h"
#include "stdint.h"

typedef struct {
    float altitude;
    float temperature;
    float water;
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
    return &model->voxels[model->width * gridy + gridx];
}
