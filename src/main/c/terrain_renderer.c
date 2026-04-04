#include "terrain_renderer.h"

void TerrainRenderer_Init(TerrainRenderer* renderer, TerrainModel* model) {
  renderer->buffer = GenImageColor(model->width, model->height, BLACK);
  renderer->texture = LoadTextureFromImage(renderer->buffer);
}

void TerrainRenderer_Update(TerrainRenderer* renderer, TerrainModel* model) {
  // rasterize
  for (int vy = 0; vy < model->height; ++vy) {
    for (int vx = 0; vx < model->width; ++vx) {
      const TerrainVoxel* voxel = Terrain_GetVoxelAt(model, vx, vy);

      uint8_t value = 255.0f * voxel->altitude;
      ImageDrawPixel(&renderer->buffer, vx, vy, (Color){value, value, value, 255});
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
