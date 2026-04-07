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
            // voxel->altitude = 0.0;
            voxel->altitude = (sample + 1.0f) / 2.0f;
            voxel->temperature =
                1.0f - fabsf(((float)vy - (float)model->height / 2.0f) / ((float)model->height / 2.0f));
            // voxel->water = (sample + 1.0f) / 2.0f;
            voxel->water = 0.01f;
            voxel->flow.x = 0.0f;
            voxel->flow.y = 0.0f;
            voxel->sediment.x = 0.0f;
            voxel->sediment.y = 0.0f;
        }
    }
}

static inline float Voxel_HeadWater(TerrainVoxel* voxel) {
    return voxel->altitude + voxel->water;
}

// static inline float Sediment_Curve(float flow, float threshold) {
//     float diff = flow - threshold;
//     return threshold * diff / sqrtf(1.0f + diff * diff);
// }

static inline float Sediment_Curve(float flow, float threshold) {
    float diff = flow - threshold;
    return diff * diff * diff;
}

void Terrain_Update(TerrainModel* model) {
    const float dt = 0.1f;
    const float dx = 1.0f;
    const float A = dx * dx;
    const float g = 9.81f;

    const float F = 0.08f;
    const float friction = powf(1.0f - F, dt);

    const float s = 0.0001f;

    // compute the flows
    for (int y = 0; y < model->height; ++y) {
        for (int x = 0; x < model->width; ++x) {
            TerrainVoxel* voxel = Terrain_GetVoxelAt(model, x, y);
            float head = Voxel_HeadWater(voxel);
            // compute x flow
            TerrainVoxel* right = Terrain_GetVoxelAt(model, x + 1, y);
            if (right) {
                voxel->flow.x = friction * voxel->flow.x + g * dt * A / dx * (head - Voxel_HeadWater(right));
                voxel->sediment.x = Sediment_Curve(voxel->flow.x, s);
            }
            // compute y flow
            TerrainVoxel* down = Terrain_GetVoxelAt(model, x, y + 1);
            if (down) {
                voxel->flow.y = friction * voxel->flow.y + g * dt * A / dx * (head - Voxel_HeadWater(down));
                voxel->sediment.y = Sediment_Curve(voxel->flow.y, s);
            }
        }
    }

    // update pass
    for (int y = 0; y < model->height; ++y) {
        for (int x = 0; x < model->width; ++x) {
            TerrainVoxel* voxel = Terrain_GetVoxelAt(model, x, y);
            TerrainVoxel* left = Terrain_GetVoxelAt(model, x - 1, y);
            TerrainVoxel* up = Terrain_GetVoxelAt(model, x, y - 1);

            // ensure total outflow can't exceed the volume of water in the cell
            float outflow = 0.0f;
            outflow += fmaxf(0.0f, voxel->flow.x);
            outflow += fmaxf(0.0f, voxel->flow.y);
            outflow += fmaxf(0.0f, left ? -left->flow.x : 0.0f);
            outflow += fmaxf(0.0f, up ? -up->flow.y : 0.0f);

            if (outflow > 0.0f) {
                float scale = fminf(1.0f, voxel->water / dt / outflow);
                if (voxel->flow.x > 0.0f)
                    voxel->flow.x *= scale;
                if (voxel->flow.y > 0.0f)
                    voxel->flow.y *= scale;
                if (left && left->flow.x < 0.0f)
                    left->flow.x *= scale;
                if (up && up->flow.y < 0.0f)
                    up->flow.y *= scale;
            }

            float flow = 0.0f;
            flow -= voxel->flow.x;
            flow -= voxel->flow.y;
            flow += left ? left->flow.x : 0.0f;
            flow += up ? up->flow.y : 0.0f;

            voxel->water = fclamp(voxel->water + flow * dt / dx, 0.0f, 1.0f);
            if (voxel->water < 1e-3) {
                voxel->water = 0.0f;
            }

            // determine sediment deposition (each dir)

            // ensure sediment out is possible            
            float sedimentx = left ? left->sediment.x : 0.0f - voxel->sediment.x;
            float sedimenty = up ? up->sediment.y : 0.0f - voxel->sediment.y;



            // sediment -= voxel->sediment.x;
            // sediment -= voxel->sediment.y;
            // sediment += left ? left->sediment.x : 0.0f;
            // sediment += up ? up->sediment.y : 0.0f;
            voxel->altitude = fclamp(voxel->altitude + sedimentx * dt + sedimenty * dt, 0.0f, 1.0f);
        }
    }
}

void Terrain_Destroy(TerrainModel* model) {
    if (model->voxels != NULL) {
        free(model->voxels);
        model->voxels = nullptr;
    }
}
