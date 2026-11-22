// Owner: Sehrish
#include "refine.h"
#include "vec3.h"

// r = position of B minus position of A, v = speed of B minus speed of A.
static bool relativeState(const OrbitPredictor& A, const OrbitPredictor& B,
                          double t, Vec3& r, Vec3& v) {
    Vec3 pa, va, pb, vb;
    if (!A.getState(t, pa, va)) return false;
    if (!B.getState(t, pb, vb)) return false;
    r = subtract(pb, pa);
    v = subtract(vb, va);
    return true;
}

bool findClosestApproach(const OrbitPredictor& A, int idA,
                         const OrbitPredictor& B, int idB,
                         double t0, double t1, double missLimit, Event& out) {
    Vec3 r, v;
    double lo = t0;
    double hi = t1;
    double best;

    // The closest moment is where (r dot v) changes from negative to positive.
    if (!relativeState(A, B, lo, r, v)) return false;
    double fLo = dot(r, v);
    if (!relativeState(A, B, hi, r, v)) return false;
    double fHi = dot(r, v);

    if (fLo >= 0) {
        best = lo;               // already moving apart: closest at the start
    } else if (fHi <= 0) {
        best = hi;               // still coming closer: closest at the end
    } else {
        for (int i = 0; i < 40; i++) {
            double mid = (lo + hi) / 2.0;
            relativeState(A, B, mid, r, v);
            if (dot(r, v) < 0) {
                lo = mid;        // still getting closer: look at the later half
            } else {
                hi = mid;        // moving apart: look at the earlier half
            }
        }
        best = (lo + hi) / 2.0;
    }

    if (!relativeState(A, B, best, r, v)) return false;
    double miss = length(r);
    if (miss > missLimit) {
        return false;
    }

    out.id = 0;
    out.t = best;
    out.a = idA;
    out.b = idB;
    out.miss = miss;
    out.relSpeed = length(v);
    out.risk = 0;
    out.level = 0;
    return true;
}
