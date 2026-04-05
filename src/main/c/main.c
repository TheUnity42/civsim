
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
    Terrain_Gen(&app->terrain);

    // init terrain renderer
    TerrainRenderer_Init(&app->terrain_renderer, &app->terrain);
}

void Application_Loop(Application* app) {
    int regen = 0;
    int run = 0;

    int frame = 0;
    while (!WindowShouldClose()) {
        // begin updates
        if (regen) {
            regen = 0;
            Terrain_Gen(&app->terrain);
        }
        if (run) {
            Terrain_Update(&app->terrain);
        }
        TerrainRenderer_Update(&app->terrain_renderer, &app->terrain);

        // begin rendering
        BeginDrawing();
        ClearBackground(RAYWHITE); // wipe

        // draw terrain
        TerrainRenderer_Draw(&app->terrain_renderer, (Vector2){25, 75}, 1.0f);

        // draw UI
        // simplex controls
        Rectangle rect = {50, 10, 75, 20};
        GuiSlider(rect, "Scale", TextFormat("%0.2f", app->terrain.scale), &app->terrain.scale, -3.0f, 1.0f);
        rect.x += 2 * rect.width + 10;
        GuiSlider(rect,
                  "Octaves",
                  TextFormat("%d", (int)app->terrain.simplex.octaves),
                  &app->terrain.simplex.octaves,
                  1.0f,
                  10.0f);
        rect.x += 2 * rect.width + 10;
        GuiSlider(rect,
                  "Persist",
                  TextFormat("%0.2f", app->terrain.simplex.persistence),
                  &app->terrain.simplex.persistence,
                  0.1f,
                  1.0f);
        rect.x += 2 * rect.width + 10;
        GuiSlider(rect,
                  "Lacuna",
                  TextFormat("%0.2f", app->terrain.simplex.lacunarity),
                  &app->terrain.simplex.lacunarity,
                  1.0f,
                  4.0f);
        rect.x += 2 * rect.width;
        regen = GuiButton(rect, "Regen");

        // map mode selector
        GuiComboBox((Rectangle){20, 40, 125, 20}, "Altitude;Temperature;Water;Flow;Water+Altitude", &app->terrain_renderer.style);

        if (GuiButton((Rectangle){655, 40, 100, 20}, "Simulate")) {
            run = !run;
        }

        DrawText(run ? "Running" : "Stopped", 40, 80, 10, GREEN);
        DrawText(TextFormat("%d", frame++), 40, 95, 10, GREEN);
        DrawText(TextFormat("%d", GetFPS()), 40, 110, 10, GREEN);

        EndDrawing();
    }
}

void Application_Destroy(Application* app) {
    TerrainRenderer_Destroy(&app->terrain_renderer);
    Terrain_Destroy(&app->terrain);
    CloseWindow();
}
