// Owner: Sehrish
#include "safety_check.h"
#include "screener.h"
#include "refine.h"

bool hasNewCloseApproach(const OrbitPredictor& moved, int satIndex,
                         const DynamicArray<OrbitPredictor>& predictors, int partnerIndex,
                         double fromTime, double toTime, double stepSeconds,
                         double cellSize, double missLimit) {
    int count = predictors.size();
    int step = 0;

    for (double t = fromTime; t <= toTime; t = t + stepSeconds) {
        // Positions of everybody at this time. The satellite uses its new road.
        DynamicArray<Vec3> pos;
        DynamicArray<int> valid;
        for (int i = 0; i < count; i++) {
            Vec3 p, v;
            bool ok;
            if (i == satIndex) {
                ok = moved.getState(t, p, v);
            } else {
                ok = predictors[i].getState(t, p, v);
            }
            if (!ok) {
                p.x = 0;
                p.y = 0;
                p.z = 0;
            }
            pos.pushBack(p);
            valid.pushBack(ok ? 1 : 0);
        }

        DynamicArray<Pair> candidates;
        screenStep(pos, valid, cellSize, step, candidates);

        for (int k = 0; k < candidates.size(); k++) {
            int other;
            if (candidates[k].a == satIndex) {
                other = candidates[k].b;
            } else if (candidates[k].b == satIndex) {
                other = candidates[k].a;
            } else {
                continue;
            }
            if (other == partnerIndex) {
                continue;
            }

            double t0 = t - stepSeconds;
            double t1 = t + stepSeconds;
            Event now;
            if (findClosestApproach(moved, satIndex, predictors[other], other, t0, t1, missLimit, now)) {
                // Close now. Was it also close before the burn?
                Event before;
                if (!findClosestApproach(predictors[satIndex], satIndex, predictors[other], other,
                                         t0, t1, missLimit, before)) {
                    return true;
                }
            }
        }
        step++;
    }
    return false;
}
