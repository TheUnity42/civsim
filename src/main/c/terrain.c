#include "terrain.h"
#include "include/algorithms.h"
#include "random.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>

void Terrain_Init(TerrainModel* model, PCG32* rng, int width, int height) {
    model->width = (uint16_t)width;
    model->height = (uint16_t)height;
    model->scale = -2.4f;
    Simplex_Init(&model->simplex, rng, 3, 0.15f, 3.0f);
    model->voxels = calloc(((unsigned long long)(width * height)), sizeof(TerrainVoxel));
}

void Terrain_Gen(TerrainModel* model) {
    // get the scaling factor
    const float scale = powf(10.0f, model->scale);

    for (int vy = 0; vy < model->height; ++vy) {
        for (int vx = 0; vx < model->width; ++vx) {
            TerrainVoxel* voxel = Terrain_GetVoxelAt(model, vx, vy);
            // voxel->altitude = (float)rand() / RAND_MAX;
            float sample = Simplex_FBM(&model->simplex, (float)vx * scale, (float)vy * scale);
            voxel->altitude = (sample + 1.0f) / 2.0f;
            voxel->temperature =
                1.0f - fabsf(((float)vy - (float)model->height / 2.0f) / ((float)model->height / 2.0f));
            voxel->water = 0.01f;
        }
    }
}

static inline float Voxel_HeadWater(TerrainVoxel* voxel) {
    return voxel->altitude + voxel->water;
}

static void WaterFlow(float dt, TerrainVoxel* voxel, int x, int y, TerrainModel* model) {
    const float K = 5.0f;
    const float D = 0.97f;

    float head = Voxel_HeadWater(voxel);
    float outflow = 0.0f;
    float outflows[4] = {0.0f};
    for (int f = 0; f < 4; ++f) {
        TerrainVoxel* neighbor = Terrain_GetNeighbor(model, x, y, f);
        if (neighbor && Voxel_HeadWater(neighbor) < head - 1e-4) {
            outflows[f] = dt * K * (head - Voxel_HeadWater(neighbor));
            outflow += outflows[f];
        }
    }

    float scale = 1.0f;
    if (outflow > 1e-6) {
        // scale outgoing flows to ensure the total flow isn't greater than the water in this cell
        scale = fminf(1.0f, voxel->water / (outflow * dt));
    }
    for (int f = 0; f < 4; ++f) {
        TerrainVoxel* neighbor = Terrain_GetNeighbor(model, x, y, f);
        if (neighbor && outflows[f] > 0.0f) {
            neighbor->inflows[Terrain_ComplimentaryNeighbor(f)] += -1.0f * scale * outflows[f];
        }
    }
}

void Terrain_Update(TerrainModel* model) {
    const float dt = 0.01f;

    // rates pass
    for (int y = 0; y < model->height; ++y) {
        for (int x = 0; x < model->width; ++x) {
            TerrainVoxel* voxel = Terrain_GetVoxelAt(model, x, y);
            // get the flow rates of water
            WaterFlow(dt, voxel, x, y, model);
        }
    }

    // update pass
    for (int y = 0; y < model->height; ++y) {
        for (int x = 0; x < model->width; ++x) {
            TerrainVoxel* voxel = Terrain_GetVoxelAt(model, x, y);

            // update the water level in this cell based on the flow rate
            float flow = 0.0f;
            for (int f = 0; f < 4; ++f) {
                flow += voxel->inflows[f];
                voxel->inflows[f] = 0.0f;
            }
            voxel->water = fclamp(voxel->water + dt * flow, 0.0f, 1.0f);
        }
    }
}

void Terrain_Destroy(TerrainModel* model) {
    if (model->voxels != NULL) {
        free(model->voxels);
        model->voxels = nullptr;
    }
}
