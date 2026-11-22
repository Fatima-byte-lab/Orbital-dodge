// Owner: Kiran
// Risk score and Green / Yellow / Red levels.
#pragma once
#include <string>

// Combined radius of the two objects, assumed for the demo (in km).
const double COMBINED_RADIUS_KM = 0.05;

// probability = (R*R / (2*s*s)) * exp(-d*d / (2*s*s))
// d = miss distance, s = assumed uncertainty, R = combined radius. All in km.
double computeRisk(double missKm, double sigmaKm, double radiusKm);

// 2 = RED, 1 = YELLOW, 0 = GREEN
int classify(double risk, double redLimit, double yellowLimit);

std::string levelName(int level);
