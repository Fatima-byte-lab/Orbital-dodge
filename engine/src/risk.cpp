// Owner: Kiran
#include "risk.h"
#include <cmath>

double computeRisk(double missKm, double sigmaKm, double radiusKm) {
    double twoSigmaSquared = 2.0 * sigmaKm * sigmaKm;
    return (radiusKm * radiusKm / twoSigmaSquared) * std::exp(-(missKm * missKm) / twoSigmaSquared);
}

int classify(double risk, double redLimit, double yellowLimit) {
    if (risk >= redLimit) return 2;
    if (risk >= yellowLimit) return 1;
    return 0;
}

std::string levelName(int level) {
    if (level == 2) return "RED";
    if (level == 1) return "YELLOW";
    return "GREEN";
}
