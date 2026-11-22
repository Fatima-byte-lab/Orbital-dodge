// Owner: Sehrish
// Screening: throw away almost all pairs, keep the pairs that might be close.
#pragma once
#include "types.h"
#include "dynamic_array.h"

struct Pair {
    int a;      // index of object A in the array
    int b;      // index of object B in the array
    int step;   // time step number
};

// Fast way: uses the spatial hash.
// valid[i] is 1 if object i has a good position at this step, 0 if not.
void screenStep(const DynamicArray<Vec3>& pos, const DynamicArray<int>& valid,
                double cellSize, int step, DynamicArray<Pair>& out);

// Slow honest way: checks every pair. Used only to test the fast way.
void bruteForceStep(const DynamicArray<Vec3>& pos, const DynamicArray<int>& valid,
                    double limit, int step, DynamicArray<Pair>& out);
