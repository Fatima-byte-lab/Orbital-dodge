// Owner: Sehrish
// Find the exact time and distance of the closest approach of two objects.
#pragma once
#include "types.h"
#include "sgp4_wrapper.h"

// Looks between time t0 and time t1.
// Gives back true and fills 'out' if the miss distance is smaller than missLimit.
bool findClosestApproach(const OrbitPredictor& A, int idA,
                         const OrbitPredictor& B, int idB,
                         double t0, double t1, double missLimit, Event& out);
