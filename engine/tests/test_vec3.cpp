#include <iostream>
#include "vec3.h"

int main() {
    Vec3 a = makeVec(1, 2, 3);
    Vec3 b = makeVec(4, 6, 8);

    Vec3 s = add(a, b);
    if (s.x == 5 && s.y == 8 && s.z == 11) std::cout << "PASS: add" << std::endl;
    else std::cout << "FAIL: add" << std::endl;

    Vec3 d = subtract(b, a);
    if (d.x == 3 && d.y == 4 && d.z == 5) std::cout << "PASS: subtract" << std::endl;
    else std::cout << "FAIL: subtract" << std::endl;

    if (dot(a, b) == 4 + 12 + 24) std::cout << "PASS: dot" << std::endl;
    else std::cout << "FAIL: dot" << std::endl;

    if (length(makeVec(3, 4, 0)) == 5) std::cout << "PASS: length" << std::endl;
    else std::cout << "FAIL: length" << std::endl;

    Vec3 k = scale(a, 2);
    if (k.x == 2 && k.y == 4 && k.z == 6) std::cout << "PASS: scale" << std::endl;
    else std::cout << "FAIL: scale" << std::endl;

    return 0;
}
