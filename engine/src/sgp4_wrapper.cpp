// Owner: Sehrish
#include "sgp4_wrapper.h"
#include "vec3.h"
#include "SGP4.h"
#include "Tle.h"
#include <memory>
#include <stdexcept>
#include <sstream>

OrbitPredictor::OrbitPredictor() {
    minutesToStart = 0;
    working = false;
    burnActive = false;
    burnTime = 0;
    burnRate = 0;
}

double tleEpochJulian(const Object& obj) {
    try {
        libsgp4::Tle tle(obj.name, obj.line1, obj.line2);
        return tle.Epoch().ToJulian();
    } catch (const std::exception&) {
        return -1;
    }
}

std::string tleEpochText(const Object& obj) {
    try {
        libsgp4::Tle tle(obj.name, obj.line1, obj.line2);
        std::ostringstream text;
        text << tle.Epoch();
        return text.str();
    } catch (const std::exception&) {
        return "unknown";
    }
}

void OrbitPredictor::setup(const Object& obj, double startJulian) {
    working = false;
    burnActive = false;
    try {
        libsgp4::Tle tle(obj.name, obj.line1, obj.line2);
        std::shared_ptr<libsgp4::SGP4> sgp4(new libsgp4::SGP4(tle));
        model = std::static_pointer_cast<void>(sgp4);
        minutesToStart = (startJulian - tle.Epoch().ToJulian()) * 1440.0;
        working = true;
    } catch (const std::exception&) {
        working = false;     // the library could not use this TLE
    }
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

    // 1. Ask the SGP4 library. tsince is in minutes from the TLE epoch.
    try {
        libsgp4::SGP4* sgp4 = static_cast<libsgp4::SGP4*>(model.get());
        double tsince = minutesToStart + t / 60.0;
        libsgp4::Eci state = sgp4->FindPosition(tsince);
        libsgp4::Vector p = state.Position();
        libsgp4::Vector v = state.Velocity();
        pos = makeVec(p.x, p.y, p.z);
        vel = makeVec(v.x, v.y, v.z);
    } catch (const std::exception&) {
        return false;        // the object has decayed or the model failed
    }

    // 2. The simple burn: slide along the path.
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