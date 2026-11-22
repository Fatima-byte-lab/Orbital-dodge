#include <iostream>
#include "risk.h"

int main() {
    // sigma = 1 km and radius = 0.05 km: the biggest possible risk is 0.05 x 0.05 / 2 = 0.00125
    double r0 = computeRisk(0.0, 1.0, 0.05);
    if (r0 > 0.00124 && r0 < 0.00126) std::cout << "PASS: risk at miss 0 is 0.00125" << std::endl;
    else std::cout << "FAIL: risk at miss 0 is 0.00125: " << r0 << std::endl;

    double r1 = computeRisk(1.0, 1.0, 0.05);
    double r3 = computeRisk(3.0, 1.0, 0.05);
    double r6 = computeRisk(6.0, 1.0, 0.05);
    if (r0 > r1 && r1 > r3 && r3 > r6) std::cout << "PASS: risk goes down when the miss distance goes up" << std::endl;
    else std::cout << "FAIL: risk goes down when the miss distance goes up" << std::endl;

    if (classify(r1, 0.0001, 0.00001) == 2) std::cout << "PASS: miss 1 km is RED" << std::endl;
    else std::cout << "FAIL: miss 1 km is RED" << std::endl;
    if (classify(computeRisk(2.7, 1.0, 0.05), 0.0001, 0.00001) == 1) std::cout << "PASS: miss 2.7 km is YELLOW" << std::endl;
    else std::cout << "FAIL: miss 2.7 km is YELLOW" << std::endl;
    if (classify(r6, 0.0001, 0.00001) == 0) std::cout << "PASS: miss 6 km is GREEN" << std::endl;
    else std::cout << "FAIL: miss 6 km is GREEN" << std::endl;

    if (classify(0.0001, 0.0001, 0.00001) == 2) std::cout << "PASS: exactly the red limit is RED" << std::endl;
    else std::cout << "FAIL: exactly the red limit is RED" << std::endl;

    if (levelName(2) == "RED" && levelName(1) == "YELLOW" && levelName(0) == "GREEN") std::cout << "PASS: level names" << std::endl;
    else std::cout << "FAIL: level names" << std::endl;

    return 0;
}
