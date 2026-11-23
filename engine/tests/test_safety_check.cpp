#include <iostream>
#include "safety_check.h"
#include "tle_loader.h"
#include "sgp4_wrapper.h"

int main() {
    DynamicArray<Object> objects;
    Logger log;
    int skipped = 0;
    int loaded = loadCatalog("data/sample_catalog.txt", objects, log, skipped);
    if (loaded >= 6) std::cout << "PASS: sample catalog is loaded" << std::endl;
    else {
        std::cout << "FAIL: sample catalog is loaded (run from the main Orbital-dodge folder)" << std::endl;
        return 1;
    }

    double startJulian = tleEpochJulian(objects[0]);
    DynamicArray<OrbitPredictor> predictors;
    for (int i = 0; i < objects.size(); i++) {
        OrbitPredictor p;
        p.setup(objects[i], startJulian);
        predictors.pushBack(p);
    }

    // Object 0 (PAKSAT-DEMO) and object 1 (the debris) meet. With no burn there is nothing new.
    bool news = hasNewCloseApproach(predictors[0], 0, predictors, 1, 0, 3000, 30, 300, 10);
    if (!news) std::cout << "PASS: no burn means no new close approach" << std::endl;
    else std::cout << "FAIL: no burn means no new close approach" << std::endl;

    // Now pretend that the original road of the satellite was somewhere else.
    // The moved satellite is close to the debris, the original was not: this is NEW.
    DynamicArray<OrbitPredictor> changed = predictors;
    changed[0] = predictors[10];
    bool trap = hasNewCloseApproach(predictors[0], 0, changed, -1, 13500, 14500, 30, 300, 10);
    if (trap) std::cout << "PASS: a new close approach is found" << std::endl;
    else std::cout << "FAIL: a new close approach is found" << std::endl;

    // The same situation but the debris is the partner: it does not count as new.
    bool partner = hasNewCloseApproach(predictors[0], 0, changed, 1, 13500, 14500, 30, 300, 10);
    if (!partner) std::cout << "PASS: the partner object is not counted as new" << std::endl;
    else std::cout << "FAIL: the partner object is not counted as new" << std::endl;

    // A time range before the meeting: nothing is close yet.
    bool early = hasNewCloseApproach(predictors[0], 0, changed, -1, 100, 600, 30, 300, 10);
    if (!early) std::cout << "PASS: nothing is close before the meeting time" << std::endl;
    else std::cout << "FAIL: nothing is close before the meeting time" << std::endl;

    return 0;
}