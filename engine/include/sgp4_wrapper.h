// Owner: Sehrish
// OrbitPredictor: "the fortune teller".
// You give it one Object. Then you ask: where will it be at time t?
//
// IMPORTANT: this version uses a simple two-body orbit (a stand-in).
// The proposal says we use a ready-made SGP4 library. To switch,
// only the body of getState() in sgp4_wrapper.cpp changes.
// Everything else in the project stays the same.
#pragma once
#include "types.h"

class OrbitPredictor {
private:
    double semiMajor;       // km
    double ecc;
    double inc;             // radians
    double raan;            // radians
    double argp;            // radians
    double meanAnom0;       // radians
    double meanMotionRad;   // radians per second
    bool working;

    bool burnActive;
    double burnTime;        // seconds
    double burnRate;        // km per second, signed (+ prograde, - retrograde)

public:
    OrbitPredictor();
    void setup(const Object& obj);
    bool getState(double t, Vec3& pos, Vec3& vel) const;
    bool isWorking() const;

    // Simple burn model: after the burn the satellite slides along its path
    // by about 3 x burnRate x (time since the burn).
    void setBurn(double time, double alongTrackKmPerSec);
    void clearBurn();
};
