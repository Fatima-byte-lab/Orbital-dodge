// Owner: Sehrish
// Shared structures. Everyone includes this file.
#pragma once
#include <string>

struct Vec3 {
    double x;
    double y;
    double z;
};

// One satellite or one piece of debris.
struct Object {
    int id;
    std::string name;
    std::string type;       // PAYLOAD, DEBRIS or ROCKET_BODY
    int isProtected;        // 1 = protected satellite, 0 = not
    std::string line1;      // TLE line 1
    std::string line2;      // TLE line 2
    double inclination;     // degrees
    double raan;            // degrees
    double eccentricity;
    double argPerigee;      // degrees
    double meanAnomaly;     // degrees
    double meanMotion;      // revolutions per day
};

// One close approach.
struct Event {
    int id;
    double t;               // seconds from the start of the window
    int a;                  // object id of A
    int b;                  // object id of B
    double miss;            // miss distance in km
    double relSpeed;        // relative speed in km/s
    double risk;            // simplified probability
    int level;              // 0 = GREEN, 1 = YELLOW, 2 = RED
};

// One photo of an object: where it is at one time.
struct Sample {
    int id;
    double t;
    Vec3 pos;
};

// One line of maneuvers.csv.
struct ManeuverRecord {
    int eventId;
    int satId;
    double burnT;
    double dv;              // metres per second
    std::string direction;  // PROGRADE or RETROGRADE
    double newMiss;
    std::string status;     // ACCEPTED or REJECTED
};

// Ranking rule: higher risk first. If the risk is equal, earlier time first.
inline bool eventComesFirst(const Event& x, const Event& y) {
    if (x.risk > y.risk) return true;
    if (x.risk < y.risk) return false;
    return x.t < y.t;
}
