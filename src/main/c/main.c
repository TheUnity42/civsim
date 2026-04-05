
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

    // configure RNG
    PCG_Seed(&app->rng, 0, 12345);

    // init terrain
    Terrain_Init(&app->terrain, &app->rng, app->width - 50, app->height - 100);

    // init terrain renderer
    TerrainRenderer_Init(&app->terrain_renderer, &app->terrain);
}

void Application_Loop(Application* app) {
    while (!WindowShouldClose()) {
        // begin updates
        Terrain_Gen(&app->terrain);
        TerrainRenderer_Update(&app->terrain_renderer, &app->terrain);

        // begin rendering
        BeginDrawing();
        ClearBackground(RAYWHITE); // wipe

        // draw terrain
        TerrainRenderer_Draw(&app->terrain_renderer, (Vector2){25, 75}, 1.0f);

        // draw UI
        GuiSlider((Rectangle){50, 10, 100, 20},
                  "Scale",
                  TextFormat("%0.2f", app->terrain.scale),
                  &app->terrain.scale,
                  -6.0f,
                  6.0f);
        GuiSlider((Rectangle){250, 10, 100, 20},
                  "Octaves",
                  TextFormat("%d", (int)app->terrain.simplex.octaves),
                  &app->terrain.simplex.octaves,
                  1.0f,
                  10.0f);
        GuiSlider((Rectangle){450, 10, 100, 20},
                  "Persist",
                  TextFormat("%0.2f", app->terrain.simplex.persistence),
                  &app->terrain.simplex.persistence,
                  0.1f,
                  1.0f);
        GuiSlider((Rectangle){650, 10, 100, 20},
                  "Lacuna",
                  TextFormat("%0.2f", app->terrain.simplex.lacunarity),
                  &app->terrain.simplex.lacunarity,
                  1.0f,
                  4.0f);

        EndDrawing();
    }
}

void Application_Destroy(Application* app) {
    Terrain_Destroy(&app->terrain);
    CloseWindow();
}
