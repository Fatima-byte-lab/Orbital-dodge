// Owner: Sehrish
#include "sgp4_wrapper.h"
#include "vec3.h"
#include <cmath>

static const double PI = 3.14159265358979323846;
static const double MU = 398600.4418;       // km^3 / s^2
static const double EARTH_RADIUS = 6378.0;  // km

OrbitPredictor::OrbitPredictor() {
    semiMajor = 0;
    ecc = 0;
    inc = 0;
    raan = 0;
    argp = 0;
    meanAnom0 = 0;
    meanMotionRad = 0;
    working = false;
    burnActive = false;
    burnTime = 0;
    burnRate = 0;
}

void OrbitPredictor::setup(const Object& obj) {
    inc = obj.inclination * PI / 180.0;
    raan = obj.raan * PI / 180.0;
    argp = obj.argPerigee * PI / 180.0;
    meanAnom0 = obj.meanAnomaly * PI / 180.0;
    ecc = obj.eccentricity;
    meanMotionRad = obj.meanMotion * 2.0 * PI / 86400.0;

    working = true;
    if (meanMotionRad <= 0) working = false;
    if (ecc < 0 || ecc >= 0.9) working = false;

    if (working) {
        semiMajor = std::pow(MU / (meanMotionRad * meanMotionRad), 1.0 / 3.0);
        // The lowest point of the orbit is under the ground: the object has fallen.
        if (semiMajor * (1.0 - ecc) < EARTH_RADIUS) working = false;
    }
    burnActive = false;
}

bool OrbitPredictor::isWorking() const {
    return working;
}

void OrbitPredictor::setBurn(double time, double alongTrackKmPerSec) {
    burnActive = true;
    burnTime = time;
    burnRate = alongTrackKmPerSec;
}

void OrbitPredictor::clearBurn() {
    burnActive = false;
}

bool OrbitPredictor::getState(double t, Vec3& pos, Vec3& vel) const {
    if (!working) {
        return false;
    }

    // 1. Mean anomaly at time t, kept between 0 and 2 pi.
    double M = std::fmod(meanAnom0 + meanMotionRad * t, 2.0 * PI);
    if (M < 0) M += 2.0 * PI;

    // 2. Solve Kepler's equation for E by repeating a small step.
    double E = M;
    for (int i = 0; i < 12; i++) {
        E = E - (E - ecc * std::sin(E) - M) / (1.0 - ecc * std::cos(E));
    }

    // 3. Position and speed inside the flat orbit plane.
    double root = std::sqrt(1.0 - ecc * ecc);
    double xp = semiMajor * (std::cos(E) - ecc);
    double yp = semiMajor * root * std::sin(E);
    double factor = semiMajor * meanMotionRad / (1.0 - ecc * std::cos(E));
    double vxp = -factor * std::sin(E);
    double vyp = factor * root * std::cos(E);

    // 4. Turn the flat orbit into 3D with the three angles.
    double cO = std::cos(raan);
    double sO = std::sin(raan);
    double cw = std::cos(argp);
    double sw = std::sin(argp);
    double ci = std::cos(inc);
    double si = std::sin(inc);

    double r11 = cO * cw - sO * sw * ci;
    double r12 = -cO * sw - sO * cw * ci;
    double r21 = sO * cw + cO * sw * ci;
    double r22 = -sO * sw + cO * cw * ci;
    double r31 = sw * si;
    double r32 = cw * si;

    pos = makeVec(r11 * xp + r12 * yp, r21 * xp + r22 * yp, r31 * xp + r32 * yp);
    vel = makeVec(r11 * vxp + r12 * vyp, r21 * vxp + r22 * vyp, r31 * vxp + r32 * vyp);

    // 5. The simple burn: slide along the path.
    if (burnActive && t >= burnTime) {
        double speed = length(vel);
        if (speed > 0) {
            Vec3 direction = scale(vel, 1.0 / speed);
            double slide = 3.0 * burnRate * (t - burnTime);
            pos = add(pos, scale(direction, slide));
            vel = add(vel, scale(direction, 3.0 * burnRate));
        }
    }
    return true;
}
