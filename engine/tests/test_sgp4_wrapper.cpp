#include <iostream>
#include "sgp4_wrapper.h"
#include "vec3.h"

static Object makeObject(double inc, double ecc, double M, double n) {
    Object o;
    o.id = 1;
    o.name = "TEST";
    o.type = "PAYLOAD";
    o.isProtected = 0;
    o.inclination = inc;
    o.raan = 0;
    o.eccentricity = ecc;
    o.argPerigee = 0;
    o.meanAnomaly = M;
    o.meanMotion = n;
    return o;
}

int main() {
    // A circular orbit like the space station: 15.5 revolutions per day.
    Object o = makeObject(51.6, 0.0, 0.0, 15.5);
    OrbitPredictor p;
    p.setup(o);

    if (p.isWorking()) std::cout << "PASS: object is working" << std::endl;
    else std::cout << "FAIL: object is working" << std::endl;

    Vec3 pos, vel;
    p.getState(0, pos, vel);
    double r = length(pos);
    double speed = length(vel);
    if (r > 6700 && r < 6900) std::cout << "PASS: distance from Earth centre is about 6780 km" << std::endl;
    else std::cout << "FAIL: distance from Earth centre is about 6780 km: " << r << std::endl;

    if (speed > 7.5 && speed < 7.8) std::cout << "PASS: speed is about 7.66 km/s" << std::endl;
    else std::cout << "FAIL: speed is about 7.66 km/s: " << speed << std::endl;

    // After exactly one period the object is back in the same place.
    double period = 86400.0 / 15.5;
    Vec3 pos2, vel2;
    p.getState(period, pos2, vel2);
    if (length(subtract(pos, pos2)) < 1.0) std::cout << "PASS: back at the start after one period" << std::endl;
    else std::cout << "FAIL: back at the start after one period" << std::endl;

    // The distance from the centre stays the same on a circular orbit.
    Vec3 pos3, vel3;
    p.getState(1234.5, pos3, vel3);
    double r3 = length(pos3);
    if (r3 > r - 1 && r3 < r + 1) std::cout << "PASS: circular orbit keeps its height" << std::endl;
    else std::cout << "FAIL: circular orbit keeps its height" << std::endl;

    // An object that has fallen is not working.
    Object low = makeObject(51.6, 0.0, 0.0, 17.5);
    OrbitPredictor q;
    q.setup(low);
    if (!q.isWorking()) std::cout << "PASS: fallen object is not working" << std::endl;
    else std::cout << "FAIL: fallen object is not working" << std::endl;
    if (!q.getState(0, pos, vel)) std::cout << "PASS: getState gives false for a fallen object" << std::endl;
    else std::cout << "FAIL: getState gives false for a fallen object" << std::endl;

    // The burn: the satellite slides along its path by 3 x rate x time.
    OrbitPredictor moved = p;
    moved.setBurn(1000, 0.001);       // 1 m/s forward
    Vec3 a1, v1, a2, v2;
    p.getState(3000, a1, v1);
    moved.getState(3000, a2, v2);
    double slide = length(subtract(a1, a2));
    double expected = 3.0 * 0.001 * 2000.0;    // 6 km
    if (slide > expected * 0.99 && slide < expected * 1.01) std::cout << "PASS: burn slides the satellite by about 6 km" << std::endl;
    else std::cout << "FAIL: burn slides the satellite by about 6 km: " << slide << std::endl;

    Vec3 b1, w1, b2, w2;
    p.getState(500, b1, w1);
    moved.getState(500, b2, w2);
    if (length(subtract(b1, b2)) < 0.000001) std::cout << "PASS: nothing changes before the burn" << std::endl;
    else std::cout << "FAIL: nothing changes before the burn" << std::endl;

    moved.clearBurn();
    moved.getState(3000, a2, v2);
    if (length(subtract(a1, a2)) < 0.000001) std::cout << "PASS: clearBurn removes the burn" << std::endl;
    else std::cout << "FAIL: clearBurn removes the burn" << std::endl;

    return 0;
}
