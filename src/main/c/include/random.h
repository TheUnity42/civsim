#pragma once

#include <stdint.h>

typedef struct {
    uint64_t state;
    uint64_t inc;
} PCG32;

typedef struct {
    float octaves;
    float persistence;
    float lacunarity;
    uint8_t permutation[256];
} Simplex;

void PCG_Seed(PCG32* rng, uint64_t seed_state, uint64_t seed_sequence);
uint32_t PCG_Next(PCG32* rng);
float PCG_NextFloat(PCG32* rng);

void Simplex_Init(Simplex* simplex, PCG32* rng, uint8_t octaves, float persistence, float lacunarity);
float Simplex_Noise(Simplex* simplex, float x, float y);
float Simplex_FBM(Simplex* simplex, float x, float y);
