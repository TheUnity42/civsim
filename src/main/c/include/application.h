#pragma once

#include "terrain.h"
#include "terrain_renderer.h"

typedef struct {
    int width;
    int height;
    PCG32 rng;
    TerrainModel terrain;
    TerrainRenderer terrain_renderer;
} Application;

void Application_Init(Application* app);
void Application_Loop(Application* app);
void Application_Destroy(Application* app);
