#include <iostream>
#include "decision_deadline.h"

int main() {
    if (computeDeadline(5400.0, 3600.0) == 1800.0) std::cout << "PASS: 5400 minus 3600 is 1800" << std::endl;
    else std::cout << "FAIL: 5400 minus 3600 is 1800" << std::endl;

    if (computeDeadline(1000.0, 0.0) == 1000.0) std::cout << "PASS: no lead time" << std::endl;
    else std::cout << "FAIL: no lead time" << std::endl;

    // A negative answer means it is already too late.
    if (computeDeadline(600.0, 3600.0) == -3000.0) std::cout << "PASS: negative deadline means too late" << std::endl;
    else std::cout << "FAIL: negative deadline means too late" << std::endl;

    return 0;
}
