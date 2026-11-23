#include <iostream>
#include "refine.h"
#include "tle_loader.h"

// Objects 1 and 2 of data/sample_catalog.txt (PAKSAT-DEMO and COSMOS 2251 DEB)
// are built to pass each other at about t = 14000 s with a miss distance of about 0.65 km.
int main() {
    DynamicArray<Object> objects;
    Logger log;
    int skipped = 0;
    int loaded = loadCatalog("data/sample_catalog.txt", objects, log, skipped);
    if (loaded < 2) {
        std::cout << "FAIL: sample catalog is loaded (run from the main Orbital-dodge folder)" << std::endl;
        return 1;
    }

    double start = tleEpochJulian(objects[0]);
    OrbitPredictor a;
    OrbitPredictor b;
    a.setup(objects[0], start);
    b.setup(objects[1], start);

    Event e;
    bool found = findClosestApproach(a, 1, b, 2, 13970.0, 14030.0, 10.0, e);
    if (found) std::cout << "PASS: close approach is found" << std::endl;
    else std::cout << "FAIL: close approach is found" << std::endl;

    if (e.miss > 0.5 && e.miss < 0.8) std::cout << "PASS: miss distance is about 0.65 km" << std::endl;
    else std::cout << "FAIL: miss distance is about 0.65 km: " << e.miss << std::endl;

    if (e.t > 13995 && e.t < 14005) std::cout << "PASS: time is about 14000 s" << std::endl;
    else std::cout << "FAIL: time is about 14000 s: " << e.t << std::endl;

    if (e.a == 1 && e.b == 2) std::cout << "PASS: object ids are saved" << std::endl;
    else std::cout << "FAIL: object ids are saved" << std::endl;

    if (e.relSpeed > 1.0 && e.relSpeed < 16.0) std::cout << "PASS: relative speed is sensible" << std::endl;
    else std::cout << "FAIL: relative speed is sensible: " << e.relSpeed << std::endl;

    // The miss distance is bigger than the limit: no event.
    Event none;
    if (!findClosestApproach(a, 1, b, 2, 13970.0, 14030.0, 0.3, none)) std::cout << "PASS: pair above the limit is not an event" << std::endl;
    else std::cout << "FAIL: pair above the limit is not an event" << std::endl;

    // A search interval that ends before the closest moment: the answer is the end of the interval.
    Event early;
    bool foundEarly = findClosestApproach(a, 1, b, 2, 13000.0, 13500.0, 1.0e9, early);
    if (foundEarly && early.t > 13499 && early.t <= 13500) std::cout << "PASS: closest moment at the end when still coming closer" << std::endl;
    else std::cout << "FAIL: closest moment at the end when still coming closer: " << early.t << std::endl;

    // An object that cannot be used gives no event.
    Object broken = objects[1];
    broken.line1 = "not a TLE";
    OrbitPredictor c;
    c.setup(broken, start);
    Event bad;
    if (!findClosestApproach(a, 1, c, 3, 0, 100, 1.0e9, bad)) std::cout << "PASS: unusable object gives no event" << std::endl;
    else std::cout << "FAIL: unusable object gives no event" << std::endl;

    return 0;
}