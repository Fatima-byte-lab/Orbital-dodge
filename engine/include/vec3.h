// Owner: Sehrish
// Small helper tools for 3D points and arrows.
#pragma once
#include <cmath>
#include "types.h"

inline Vec3 makeVec(double x, double y, double z) {
    Vec3 v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

inline Vec3 add(const Vec3& a, const Vec3& b) {
    return makeVec(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vec3 subtract(const Vec3& a, const Vec3& b) {
    return makeVec(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline Vec3 scale(const Vec3& a, double k) {
    return makeVec(a.x * k, a.y * k, a.z * k);
}

inline double dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline double length(const Vec3& a) {
    return std::sqrt(dot(a, a));
}
