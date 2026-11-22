#include <iostream>
#include "refine.h"

// Two objects that cross at the ascending node at time 14000 s.
// The second one is 0.00906 degrees behind, so the miss distance is about 1.0 km.
static Object makeObject(int id, double inc, double M) {
    Object o;
    o.id = id;
    o.name = "TEST";
    o.type = "PAYLOAD";
    o.isProtected = 0;
    o.inclination = inc;
    o.raan = 40.0;
    o.eccentricity = 0.0001;
    o.argPerigee = 0.0;
    o.meanAnomaly = M;
    o.meanMotion = 15.2;
    return o;
}

int main() {
    OrbitPredictor a;
    OrbitPredictor b;
    a.setup(makeObject(1, 51.6, 193.3333));
    b.setup(makeObject(2, 98.2, 193.3424));

    Event e;
    bool found = findClosestApproach(a, 1, b, 2, 13950.0, 14050.0, 10.0, e);
    if (found) std::cout << "PASS: close approach is found" << std::endl;
    else std::cout << "FAIL: close approach is found" << std::endl;

    if (e.miss > 0.9 && e.miss < 1.1) std::cout << "PASS: miss distance is about 1 km" << std::endl;
    else std::cout << "FAIL: miss distance is about 1 km: " << e.miss << std::endl;

    if (e.t > 13990 && e.t < 14010) std::cout << "PASS: time is about 14000 s" << std::endl;
    else std::cout << "FAIL: time is about 14000 s: " << e.t << std::endl;

    if (e.a == 1 && e.b == 2) std::cout << "PASS: object ids are saved" << std::endl;
    else std::cout << "FAIL: object ids are saved" << std::endl;

    if (e.relSpeed > 1.0 && e.relSpeed < 10.0) std::cout << "PASS: relative speed is sensible" << std::endl;
    else std::cout << "FAIL: relative speed is sensible: " << e.relSpeed << std::endl;

    // The miss distance is bigger than the limit: no event.
    Event none;
    if (!findClosestApproach(a, 1, b, 2, 13950.0, 14050.0, 0.5, none)) std::cout << "PASS: pair above the limit is not an event" << std::endl;
    else std::cout << "FAIL: pair above the limit is not an event" << std::endl;

    // A search interval that ends before the closest moment: the answer is the end of the interval.
    Event early;
    bool foundEarly = findClosestApproach(a, 1, b, 2, 13000.0, 13500.0, 100000.0, early);
    if (foundEarly && early.t > 13499 && early.t <= 13500) std::cout << "PASS: closest moment at the end when still coming closer" << std::endl;
    else std::cout << "FAIL: closest moment at the end when still coming closer" << std::endl;

    // A fallen object gives no event.
    Object low = makeObject(3, 51.6, 0);
    low.meanMotion = 17.5;
    OrbitPredictor c;
    c.setup(low);
    Event bad;
    if (!findClosestApproach(a, 1, c, 3, 0, 100, 100000.0, bad)) std::cout << "PASS: fallen object gives no event" << std::endl;
    else std::cout << "FAIL: fallen object gives no event" << std::endl;

    return 0;
}
