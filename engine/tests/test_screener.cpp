#include <iostream>
#include <cstdlib>
#include "screener.h"
#include "vec3.h"

static bool hasPair(const DynamicArray<Pair>& list, int a, int b) {
    for (int i = 0; i < list.size(); i++) {
        if (list[i].a == a && list[i].b == b) return true;
    }
    return false;
}

int main() {
    std::srand(99);
    DynamicArray<Vec3> pos;
    DynamicArray<int> valid;
    for (int i = 0; i < 100; i++) {
        double x = (double)(std::rand() % 2000);
        double y = (double)(std::rand() % 2000);
        double z = (double)(std::rand() % 2000) - 1000.0;
        pos.pushBack(makeVec(x, y, z));
        valid.pushBack(1);
    }
    valid[5] = 0;      // one object has no position

    DynamicArray<Pair> fast;
    DynamicArray<Pair> slow;
    screenStep(pos, valid, 300.0, 7, fast);
    bruteForceStep(pos, valid, 300.0, 7, slow);

    if (slow.size() > 0) std::cout << "PASS: the test has some close pairs (" << slow.size() << ")" << std::endl;
    else std::cout << "FAIL: the test has some close pairs" << std::endl;

    if (fast.size() == slow.size()) std::cout << "PASS: hash and brute force find the same number of pairs" << std::endl;
    else std::cout << "FAIL: hash and brute force find the same number of pairs: " << fast.size() << " and " << slow.size() << std::endl;

    bool allFound = true;
    for (int i = 0; i < slow.size(); i++) {
        if (!hasPair(fast, slow[i].a, slow[i].b)) allFound = false;
    }
    if (allFound) std::cout << "PASS: every brute force pair is found by the hash" << std::endl;
    else std::cout << "FAIL: every brute force pair is found by the hash" << std::endl;

    bool stepOk = true;
    bool noSix = true;
    for (int i = 0; i < fast.size(); i++) {
        if (fast[i].step != 7) stepOk = false;
        if (fast[i].a == 5 || fast[i].b == 5) noSix = false;
        if (fast[i].a >= fast[i].b) stepOk = false;
    }
    if (stepOk) std::cout << "PASS: step number is saved and each pair is written once" << std::endl;
    else std::cout << "FAIL: step number is saved and each pair is written once" << std::endl;
    if (noSix) std::cout << "PASS: the object without a position is skipped" << std::endl;
    else std::cout << "FAIL: the object without a position is skipped" << std::endl;

    // An empty input gives no pairs.
    DynamicArray<Vec3> noPos;
    DynamicArray<int> noValid;
    DynamicArray<Pair> none;
    screenStep(noPos, noValid, 300.0, 0, none);
    if (none.size() == 0) std::cout << "PASS: empty input gives no pairs" << std::endl;
    else std::cout << "FAIL: empty input gives no pairs" << std::endl;

    return 0;
}
