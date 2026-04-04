
#include "raygui.h"
#include "raylib.h"

#include "application.h"

#include "stdio.h"

int main(int argc, char** argv) {
  Application app;
  Application_Init(&app);
  Application_Loop(&app);
  Application_Destroy(&app);
  return 0;
}

void Application_Init(Application* app) {
  app->width = 800;
  app->height = 600;

  InitWindow(app->width, app->height, "CivSim");
  SetTargetFPS(60);

  Terrain_Init(&app->terrain, app->width - 50, app->height - 100);
  Terrain_Gen(&app->terrain);

  TerrainRenderer_Init(&app->terrain_renderer, &app->terrain);
  TerrainRenderer_Update(&app->terrain_renderer, &app->terrain);
}

void Application_Loop(Application* app) {
  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE); // wipe

    // draw terrain
    TerrainRenderer_Draw(&app->terrain_renderer, (Vector2){25, 75}, 1.0f);

    if (GuiButton((Rectangle){20, 20, 80, 20}, "Button")) {
      printf("Clicked!\n");
    }

    EndDrawing();
  }
}

void Application_Destroy(Application* app) {
  Terrain_Destroy(&app->terrain);
  CloseWindow();
}
