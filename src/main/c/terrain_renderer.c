#include "terrain_renderer.h"
#include <math.h>

void TerrainRenderer_Init(TerrainRenderer* renderer, TerrainModel* model) {
    renderer->style = 4;
    renderer->buffer = GenImageColor(model->width, model->height, BLACK);
    renderer->texture = LoadTextureFromImage(renderer->buffer);
}

void TerrainRenderer_Update(TerrainRenderer* renderer, TerrainModel* model) {
    // rasterize
    for (int vy = 0; vy < model->height; ++vy) {
        for (int vx = 0; vx < model->width; ++vx) {
            const TerrainVoxel* voxel = Terrain_GetVoxelAt(model, vx, vy);
            float base = 255.0f * voxel->altitude;

            Color color = {0, 0, 0, 255};
            if (renderer->style == 0) {
                color.r = color.g = color.b = (uint8_t)base;
            } else if (renderer->style == 1) {
                float rmult = 1.0f;
                float gmult = 1.0f;
                float bmult = 1.0f;

                if (voxel->temperature > 0.5f) {
                    // hot zone
                    float intensity = (voxel->temperature - 0.5f) / 2.0f;
                    gmult -= 0.7f * intensity;
                    bmult -= 0.4f * intensity;
                } else {
                    // cold zone
                    float intensity = (0.5f - voxel->temperature) / 2.0f;
                    rmult -= 0.9f * intensity;
                    gmult -= 0.4f * intensity;
                }

                color.r = (uint8_t)(base * rmult);
                color.g = (uint8_t)(base * gmult);
                color.b = (uint8_t)(base * bmult);
            } else if (renderer->style == 2) {
                if (voxel->water > 1e-6) {
                    color.b = (uint8_t)(50.0f + 200.0f * voxel->water);
                }
            } else if (renderer->style == 3) {
                float flow = cbrtf(voxel->flow.x * voxel->flow.x + voxel->flow.y * voxel->flow.y);

                float rmult = 1.0f;
                float gmult = 1.0f - 0.6f * flow;
                float bmult = 1.0f - 0.9f * flow;

                color.r = (uint8_t)(base * rmult);
                color.g = (uint8_t)(base * gmult);
                color.b = (uint8_t)(base * bmult);
            } else if (renderer->style == 4) {
                float rmult = 1.0f - 0.9f * voxel->water;
                float gmult = 1.0f - 0.6f * voxel->water;
                float bmult = 1.0f;

                color.r = (uint8_t)(base * rmult);
                color.g = (uint8_t)(base * gmult);
                color.b = (uint8_t)(base * bmult);
                if (voxel->water > 0.0f) {
                    color.b = 255;
                }
            }

            ImageDrawPixel(&renderer->buffer, vx, vy, color);
        }
    }
    // update texture
    UpdateTexture(renderer->texture, renderer->buffer.data);
}

void TerrainRenderer_Draw(TerrainRenderer* renderer, Vector2 position, float scale) {
    DrawTextureEx(renderer->texture, position, 0.0f, scale, WHITE);
}

void TerrainRenderer_Destroy(TerrainRenderer* renderer) {
    UnloadTexture(renderer->texture);
    UnloadImage(renderer->buffer);
}
