#include <iostream>
#include "rescreen.h"
#include "file_output.h"

static Event makeEvent(int id, int a, int b, int level) {
    Event e;
    e.id = id;
    e.t = 1000.0 * id;
    e.a = a;
    e.b = b;
    e.miss = 2.5;
    e.relSpeed = 1;
    e.risk = 0.001;
    e.level = level;
    return e;
}

int main() {
    DynamicArray<Event> oldRun;
    oldRun.pushBack(makeEvent(1, 1, 2, 1));      // pair 1-2, YELLOW
    oldRun.pushBack(makeEvent(2, 3, 4, 0));      // pair 3-4, GREEN (it will be gone)

    DynamicArray<Event> newRun;
    newRun.pushBack(makeEvent(1, 2, 1, 2));      // pair 1-2 again (reversed), now RED
    newRun.pushBack(makeEvent(2, 5, 6, 0));      // pair 5-6 is new

    int added, gone, changed;
    compareRuns(oldRun, newRun, added, gone, changed);
    if (added == 1) std::cout << "PASS: 1 new event" << std::endl;
    else std::cout << "FAIL: 1 new event: " << added << std::endl;
    if (gone == 1) std::cout << "PASS: 1 event is gone" << std::endl;
    else std::cout << "FAIL: 1 event is gone: " << gone << std::endl;
    if (changed == 1) std::cout << "PASS: 1 event changed level (pair order does not matter)" << std::endl;
    else std::cout << "FAIL: 1 event changed level: " << changed << std::endl;

    compareRuns(oldRun, oldRun, added, gone, changed);
    if (added == 0 && gone == 0 && changed == 0) std::cout << "PASS: the same run has no differences" << std::endl;
    else std::cout << "FAIL: the same run has no differences" << std::endl;

    // Write a file and read it back.
    writeEventsCsv("output/test_rescreen.csv", newRun);
    DynamicArray<Event> loaded;
    if (loadEventsCsv("output/test_rescreen.csv", loaded) && loaded.size() == 2) std::cout << "PASS: events.csv is read back" << std::endl;
    else std::cout << "FAIL: events.csv is read back" << std::endl;
    if (loaded.size() == 2 && loaded[0].a == 2 && loaded[0].b == 1 && loaded[0].level == 2 && loaded[1].level == 0)
        std::cout << "PASS: the values and the levels are read correctly" << std::endl;
    else std::cout << "FAIL: the values and the levels are read correctly" << std::endl;

    DynamicArray<Event> none;
    if (!loadEventsCsv("output/no_such_file.csv", none)) std::cout << "PASS: missing file gives false" << std::endl;
    else std::cout << "FAIL: missing file gives false" << std::endl;

    return 0;
}
