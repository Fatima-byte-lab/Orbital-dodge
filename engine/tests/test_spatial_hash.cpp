#include <iostream>
#include "spatial_hash.h"
#include "vec3.h"

static bool contains(const DynamicArray<int>& a, int value) {
    for (int i = 0; i < a.size(); i++) {
        if (a[i] == value) return true;
    }
    return false;
}

int main() {
    SpatialHash table(100.0, 7);

    table.insert(0, makeVec(10, 10, 10));
    table.insert(1, makeVec(150, 10, 10));     // next cell
    table.insert(2, makeVec(900, 900, 900));   // far away
    table.insert(3, makeVec(-50, -50, -50));   // negative cell, still a neighbour of cell 0

    DynamicArray<int> near;
    table.neighbours(makeVec(10, 10, 10), near);
    if (contains(near, 0)) std::cout << "PASS: finds an object in the same cell" << std::endl;
    else std::cout << "FAIL: finds an object in the same cell" << std::endl;
    if (contains(near, 1)) std::cout << "PASS: finds an object in the next cell" << std::endl;
    else std::cout << "FAIL: finds an object in the next cell" << std::endl;
    if (contains(near, 3)) std::cout << "PASS: finds an object in a negative cell" << std::endl;
    else std::cout << "FAIL: finds an object in a negative cell" << std::endl;
    if (!contains(near, 2)) std::cout << "PASS: does not find the far object" << std::endl;
    else std::cout << "FAIL: does not find the far object" << std::endl;
    if (table.size() == 4) std::cout << "PASS: size is 4" << std::endl;
    else std::cout << "FAIL: size is 4" << std::endl;

    // Many inserts must make the table bigger (rehash).
    int before = table.slotsCount();
    for (int i = 10; i < 60; i++) {
        table.insert(i, makeVec(i * 120.0, 5, 5));
    }
    if (table.slotsCount() > before) std::cout << "PASS: table grew (rehash)" << std::endl;
    else std::cout << "FAIL: table grew (rehash)" << std::endl;
    if (table.loadFactor() <= 0.75) std::cout << "PASS: load factor stays at 0.75 or less" << std::endl;
    else std::cout << "FAIL: load factor stays at 0.75 or less" << std::endl;

    DynamicArray<int> again;
    table.neighbours(makeVec(10, 10, 10), again);
    if (contains(again, 0) && contains(again, 1) && contains(again, 3)) std::cout << "PASS: objects are still found after rehash" << std::endl;
    else std::cout << "FAIL: objects are still found after rehash" << std::endl;

    table.clear();
    DynamicArray<int> empty;
    table.neighbours(makeVec(10, 10, 10), empty);
    if (table.size() == 0 && empty.size() == 0) std::cout << "PASS: clear empties the table" << std::endl;
    else std::cout << "FAIL: clear empties the table" << std::endl;

    return 0;
}
