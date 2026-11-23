// Owner: Sehrish
// OrbitPredictor: "the fortune teller".
// You give it one Object (its TLE). Then you ask: where will it be at time t?
// It uses the real SGP4 library (libsgp4, in engine/third_party/libsgp4).
//
// Time: t is in seconds from the START of the screening window. The start of the
// window is one moment (a Julian date) that is the same for every object.
// Each TLE has its own epoch (the time it was measured). The predictor works out how
// many minutes there are between the epoch and the window start, and adds t.
#pragma once
#include <memory>
#include <string>
#include "types.h"

class OrbitPredictor {
private:
    std::shared_ptr<void> model;    // the SGP4 model of this object (shared by copies)
    double minutesToStart;          // minutes from the TLE epoch to the window start
    bool working;

    bool burnActive;
    double burnTime;                // seconds
    double burnRate;                // km per second, signed (+ prograde, - retrograde)

public:
    OrbitPredictor();

    // Sets up the model from the TLE lines of the object.
    // startJulian = Julian date of the window start (see tleEpochJulian).
    void setup(const Object& obj, double startJulian);

    // Position (km) and velocity (km/s) at t seconds after the window start.
    // Gives false if the object is not usable or has decayed at that time.
    bool getState(double t, Vec3& pos, Vec3& vel) const;
    bool isWorking() const;

    // Simple burn model: after the burn the satellite slides along its path
    // by about 3 x burnRate x (time since the burn).
    void setBurn(double time, double alongTrackKmPerSec);
    void clearBurn();
};

// The epoch of a TLE as a Julian date. Gives -1 if the TLE cannot be read.
double tleEpochJulian(const Object& obj);

// The epoch as text, for example 2026-11-18 12:00:00.000000 UTC.
std::string tleEpochText(const Object& obj);