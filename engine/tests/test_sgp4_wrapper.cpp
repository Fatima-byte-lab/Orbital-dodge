#include <iostream>
#include "sgp4_wrapper.h"
#include "vec3.h"

// Satellite 00005 from the standard SGP4 verification set (Vallado).
// The published answers are: at the epoch the position is 7022.46529266 -1400.08296755 0.03995155 km,
// and 360 minutes later it is -7154.03120202 -3783.17682504 -3536.19412294 km.
static Object satellite00005() {
    Object o;
    o.id = 1;
    o.name = "00005";
    o.type = "PAYLOAD";
    o.isProtected = 0;
    o.line1 = "1 00005U 58002B   00179.78495062  .00000023  00000-0  28098-4 0  4753";
    o.line2 = "2 00005  34.2682 348.7242 1859667 331.7664  19.3264 10.82419157413667";
    return o;
}

static bool near(double a, double b, double tolerance) {
    double d = a - b;
    if (d < 0) d = -d;
    return d < tolerance;
}

int main() {
    Object o = satellite00005();
    double epoch = tleEpochJulian(o);

    if (near(epoch, 2451723.28495062, 0.00001)) std::cout << "PASS: epoch is read from the TLE" << std::endl;
    else std::cout << "FAIL: epoch is read from the TLE: " << epoch << std::endl;

    std::string text = tleEpochText(o);
    if (text.find("2000-06-27") == 0) std::cout << "PASS: epoch text is 2000-06-27" << std::endl;
    else std::cout << "FAIL: epoch text is 2000-06-27: " << text << std::endl;

    OrbitPredictor p;
    p.setup(o, epoch);
    if (p.isWorking()) std::cout << "PASS: object is working" << std::endl;
    else std::cout << "FAIL: object is working" << std::endl;

    // Window starts at the epoch: t = 0 is the epoch.
    Vec3 pos, vel;
    p.getState(0, pos, vel);
    if (near(pos.x, 7022.46529266, 0.001) && near(pos.y, -1400.08296755, 0.001) && near(pos.z, 0.03995155, 0.001))
        std::cout << "PASS: position at the epoch matches the published value" << std::endl;
    else std::cout << "FAIL: position at the epoch: " << pos.x << " " << pos.y << " " << pos.z << std::endl;
    if (near(vel.x, 1.893841015, 0.00001) && near(vel.y, 6.405893759, 0.00001) && near(vel.z, 4.534807250, 0.00001))
        std::cout << "PASS: velocity at the epoch matches the published value" << std::endl;
    else std::cout << "FAIL: velocity at the epoch" << std::endl;

    // 360 minutes = 21600 seconds later.
    p.getState(21600.0, pos, vel);
    if (near(pos.x, -7154.03120202, 0.001) && near(pos.y, -3783.17682504, 0.001) && near(pos.z, -3536.19412294, 0.001))
        std::cout << "PASS: position after 360 minutes matches the published value" << std::endl;
    else std::cout << "FAIL: position after 360 minutes: " << pos.x << " " << pos.y << " " << pos.z << std::endl;

    // The window starts 360 minutes AFTER the epoch: t = 0 must give the same answer as above.
    OrbitPredictor later;
    later.setup(o, epoch + 360.0 / 1440.0);
    later.getState(0, pos, vel);
    if (near(pos.x, -7154.03120202, 0.001) && near(pos.y, -3783.17682504, 0.001))
        std::cout << "PASS: a window that starts after the epoch is handled" << std::endl;
    else std::cout << "FAIL: a window that starts after the epoch: " << pos.x << " " << pos.y << std::endl;

    // The window starts 360 minutes BEFORE the epoch: at t = 21600 we are at the epoch.
    OrbitPredictor earlier;
    earlier.setup(o, epoch - 360.0 / 1440.0);
    earlier.getState(21600.0, pos, vel);
    if (near(pos.x, 7022.46529266, 0.001) && near(pos.y, -1400.08296755, 0.001))
        std::cout << "PASS: a window that starts before the epoch is handled" << std::endl;
    else std::cout << "FAIL: a window that starts before the epoch" << std::endl;

    // A TLE that cannot be read.
    Object bad = o;
    bad.line1 = "this is not a TLE";
    OrbitPredictor q;
    q.setup(bad, epoch);
    if (!q.isWorking() && !q.getState(0, pos, vel) && tleEpochJulian(bad) < 0)
        std::cout << "PASS: an unreadable TLE is not working" << std::endl;
    else std::cout << "FAIL: an unreadable TLE is not working" << std::endl;

    // An object that falls to Earth: satellite 28350 has decayed 7 days after its epoch.
    Object low;
    low.id = 2;
    low.name = "DECAYING";
    low.type = "PAYLOAD";
    low.isProtected = 0;
    low.line1 = "1 28350U 04020A   06167.21788666  .16154492  76267-5  18678-3 0  8894";
    low.line2 = "2 28350  64.9977 345.6130 0024870 260.7578  99.9590 16.47856722116490";
    OrbitPredictor d;
    d.setup(low, tleEpochJulian(low));
    if (d.getState(0, pos, vel) && !d.getState(10080.0 * 60.0, pos, vel))
        std::cout << "PASS: a decayed object gives false" << std::endl;
    else std::cout << "FAIL: a decayed object gives false" << std::endl;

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