#include "random.h"
#include <math.h>

void PCG_Seed(PCG32* rng, uint64_t seed_state, uint64_t seed_sequence) {
    rng->state = 0;
    rng->inc = (seed_sequence << 1u) | 1u;
    PCG_Next(rng);
    rng->state += seed_state;
    PCG_Next(rng);
}

uint32_t PCG_Next(PCG32* rng) {
    uint64_t old = rng->state;
    rng->state = old * 6364136223846793005ULL + rng->inc;
    uint32_t xorshifted = (uint32_t)((old >> 18u) ^ old) >> 27u;
    uint32_t rot = old >> 59u;
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

float PCG_NextFloat(PCG32* rng) {
    return (float)PCG_Next(rng) / 4294967296.0f;
}

void Simplex_Init(Simplex* simplex, PCG32* rng, uint8_t octaves, float persistence, float lacunarity) {
    simplex->octaves = octaves;
    simplex->persistence = persistence;
    simplex->lacunarity = lacunarity;

    // gen table
    for (int i = 0; i < 256; ++i) {
        simplex->permutation[i] = (uint8_t)i;
    }

    // shuffle
    for (int i = 0; i < 256; ++i) {
        uint32_t j = PCG_Next(rng) & (uint32_t)(i + 1);
        uint8_t tmp = simplex->permutation[i];
        simplex->permutation[i] = simplex->permutation[j];
        simplex->permutation[j] = tmp;
    }
}

static inline int32_t hash(Simplex* simplex, int i) {
    return (simplex->permutation[i % 255] * 13 + 107);
}

static inline float grad(int32_t hash, float x, float y) {
    const int32_t h = hash & 0x3F; // Convert low 3 bits of hash code
    const float u = h < 4 ? x : y; // into 8 simple gradient directions
    const float v = h < 4 ? y : x;
    return ((h & 1) ? -u : u) + ((h & 2) ? -2.0f * v : 2.0f * v); // and compute the dot product
}

float Simplex_Noise(Simplex* simplex, float x, float y) {
    // skew factors
    const float F2 = 0.366025403f;
    const float G2 = 0.211324865f;

    float n0, n1, n2;

    // skew input space
    float s = (x + y) * F2;
    int32_t i = (int32_t)floorf(x + s);
    int32_t j = (int32_t)floorf(y + s);

    // unskew origin
    float t = (float)(i + j) * G2;
    float X0 = (float)i - t;
    float Y0 = (float)j - t;
    float x0 = x - X0;
    float y0 = y - Y0;

    int32_t i1, j1;
    if (x0 > y0) {
        i1 = 1;
        j1 = 0;
    } else {
        i1 = 0;
        j1 = 1;
    }

    float x1 = x0 - (float)i1 + G2;
    float y1 = y0 - (float)j1 + G2;
    float x2 = x0 - 1.0f + 2.0f * G2;
    float y2 = y0 - 1.0f + 2.0f * G2;

    int32_t gi0 = hash(simplex, i + hash(simplex, j));
    int32_t gi1 = hash(simplex, i + i1 + hash(simplex, j + j1));
    int32_t gi2 = hash(simplex, i + 1 + hash(simplex, j + 1));

    float t0 = 0.5f - x0 * x0 - y0 * y0;
    if (t0 < 0)
        n0 = 0.0f;
    else {
        t0 *= t0;
        n0 = t0 * t0 * grad(gi0, x0, y0);
    }

    float t1 = 0.5f - x1 * x1 - y1 * y1;
    if (t1 < 0)
        n1 = 0.0f;
    else {
        t1 *= t1;
        n1 = t1 * t1 * grad(gi1, x1, y1);
    }

    float t2 = 0.5f - x2 * x2 - y2 * y2;
    if (t2 < 0)
        n2 = 0.0f;
    else {
        t2 *= t2;
        n2 = t2 * t2 * grad(gi2, x2, y2);
    }

    return 45.23065f * (n0 + n1 + n2);
}

float Simplex_FBM(Simplex* simplex, float x, float y) {
    float total = 0.0f;
    float frequency = 1.0f;
    float amplitude = 1.0f;
    float max = 0.0f;

    // sample per octave
    for (int i = 0; i < (int)simplex->octaves; ++i) {
        total += Simplex_Noise(simplex, x * frequency, y * frequency) * amplitude;
        max += amplitude;
        amplitude *= simplex->persistence;
        frequency *= simplex->lacunarity;
    }

    return total / max;
}
