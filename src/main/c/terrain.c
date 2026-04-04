#include "terrain.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>

void Terrain_Init(TerrainModel* model, int width, int height) {
  model->width = (uint16_t)width;
  model->height = (uint16_t)height;
  model->voxels = calloc((unsigned long long)(width * height), sizeof(TerrainVoxel));
}

void Terrain_Gen(TerrainModel* model) {
  for (int vy = 0; vy < model->height; ++vy) {
    for (int vx = 0; vx < model->width; ++vx) {
      TerrainVoxel* voxel = Terrain_GetVoxelAt(model, vx, vy);
      voxel->altitude = (float)rand() / RAND_MAX;
      voxel->temperature = 1.0f - fabsf(((float)vy - (float)model->height / 2.0f) / ((float)model->height / 2.0f));
      voxel->water = voxel->altitude < 0.35f ? 1.0f : 0.0f;
    }
  }
}

void Terrain_Update(TerrainModel* model) {}

void Terrain_Destroy(TerrainModel* model) {
  if (model->voxels != NULL) {
    free(model->voxels);
    model->voxels = nullptr;
  }
}
